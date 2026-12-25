// The variable console: contexts of named variables, the .var files that set them, and the commands of its command line.
#include "game/functions.h"
#include "game/files.h"
#include "game/inline/reciprocal.h"
#include "game/variables.h"
#include "newlib/stdarg.h"

// CConsole::verbosity, also the level of a message
enum {
    VERBOSITY_NONE = 0,             // messages of this level are always printed
    VERBOSITY_ERROR = 1,
    VERBOSITY_NOTIFY = 2,
    VERBOSITY_DEBUG = 3
};

enum {
    kMaxPath = 0x200,
    kMaxToken = 0xFF,               // characters without the terminator
    kMaxValue = 0xFFF
};

#define RADIANS_PER_DEGREE 0.017453292f

typedef int (*ConsoleHandler)(CConsole* console, const char* command, const char* arguments);

extern "C" {
char* __builtin_saveregs();                 // with this type va_start copies in place, without a call of memcpy
}

GP(CConsole) gConsole = 0;
S32 gVariableChanged = 0;
GP(char) gWorldVarFiles = 0;

// Conversions of the float variables, with VarConvert__Reciprocal: VarConvertFn, and VarScaleFn with VarRealUnit::scale, the bits of a float.
extern "C" {
// "real", in both directions
inline float VarConvert__Identity(float value) { return value; }

// from the text to the value
inline float VarConvert__Multiply(int scale, float value) { return value * *(float*)&scale; }

// from the value to the text
inline float VarConvert__Divide(int scale, float value) { return value / *(float*)&scale; }

// for a value that is kept as the reciprocal, in both directions
inline float VarConvert__ScaledReciprocal(int scale, float value) { return 1.0f / (value * *(float*)&scale); }
}

// The packed .var files of the world are in use: they set the values directly and no variables are created.
static inline int UsesPackedFiles() { return gWorldVarFiles != 0; }

// The first context: Array::Get(0) with the loops written in another way, which gives other code.
static inline GP(VariableContext)& GlobalContext(CConsole* self) {
    Array<GP(VariableContext)>* contexts = self->contexts.r;
    int count = contexts->count;
    int i = 0;
    while (i < 0) i += count;
    if (count <= i) {
        do i -= count; while (i >= count);
    }
    return contexts->data[i];
}

static inline int RunCommand(CConsole* self, ConsoleCommand* command, const char* name, const char* arguments) {
    CConsole* target = (CConsole*)((char*)self + command->thisDelta);
    return ((ConsoleHandler)command->handler)(target, name, arguments);
}

// Passes a new variable to its context, which owns it from then on. Deletes it if the name is taken.
static inline int AddVariable(VariableContext* context, Variable* variable) {
    if (!variable) return 0;
    if (!VariableContext__AddVariable(context, variable)) {
        delete variable;
        return 0;
    }
    return 1;
}

// Starts with the context "global", which cannot be removed.
CConsole::CConsole() : contexts(300, 4, 0, 1) {
    contexts.r->f14 = 1;
    output = 0;
    verbosity = VERBOSITY_ERROR;
    VariableContext* global = new VariableContext("global", 1, 60);
    VariableContext__MarkGlobal(global);
    CmdCon__AddContext(this, global);
    current = GlobalContext(this);
    line = 0;
    lineSize = 0;
    static ConsoleCommand consoleCommands[] = {
        { 0, -1, (void*)Cmd_exec, "exec", "\t\t<scriptfile> Runs script file." },
        { 0, -1, (void*)Cmd_global, "global", "\t\tRestores global context." },
        { 0, -1, (void*)Cmd_context, "context", "\t<cnntext> Selects context." },
        { 0, -1, (void*)Cmd_end, "end", "\t\tRestores global context." },
        { 0, -1, (void*)CmdCon__Verbosity, "verbosity", "\t<none/error/notify/debug>Verbosity." },
        { 0, -1, (void*)CmdCon__Help, "help", "\t\tShows help." },
        { 0, -1, (void*)Cmd_contexts, "contexts", "\tList available contexts." },
        { 0, -1, (void*)Cmd_list, "list", "\t\tLists variables in context." },
        { 0, -1, (void*)Cmd_save, "save", "\t\t<outfile> Saves current context to outfile." },
        { 0, -1, (void*)Cmd_echo, "echo", "\t\t<string> Echo the string." }
    };
    commandCount = sizeof(consoleCommands) / sizeof(consoleCommands[0]);
    commands = new ConsoleCommand[sizeof(consoleCommands) / sizeof(consoleCommands[0])];
    for (int i = 0; i < commandCount; i++) commands[i] = consoleCommands[i];
    directory = 0;
}

CConsole::~CConsole() {
    if (line) delete[] line;
    if (commands) delete[] commands;
    if (directory) delete[] directory;
}

extern "C" {
void CmdCon__SetOutput(CConsole* self, ConsoleOutput* output) { self->output = output; }

void CmdCon__Print(CConsole* self, const char* format, ...) {
    va_list args;
    va_start(args, format);
    CmdCon__VPrint(self, VERBOSITY_NONE, format, args);
}

void CmdCon__PrintError(CConsole* self, const char* format, ...) {
    va_list args;
    va_start(args, format);
    CmdCon__VPrint(self, VERBOSITY_ERROR, format, args);
}

void CmdCon__PrintNotify(CConsole* self, const char* format, ...) {
    va_list args;
    va_start(args, format);
    CmdCon__VPrint(self, VERBOSITY_NOTIFY, format, args);
}

// The console owns the context from then on. Returns 1 without adding it if there is one with its name.
int CmdCon__AddContext(CConsole* self, VariableContext* context) {
    if (CmdCon__FindContext(self, context->name)) return 1;
    if (self->contexts.Count() > 0 && !strcasecmp(context->name, "global")) return 0;
    int added = self->contexts.Add(context);
    CmdCon__OnContextAdded(self);
    return added;
}

// Removes and deletes a context, but not the global one.
int CmdCon__RemoveContext(CConsole* self, const char* name) {
    int index = CmdCon__FindContextIndex(self, name);
    if (index < 0) return 0;
    if (index == 0) return 0;
    return self->contexts.Delete(index);
}

// Context by name, 0 if there is none.
VariableContext* CmdCon__FindContext(CConsole* self, const char* name) {
    int index = CmdCon__FindContextIndex(self, name);
    if (index < 0) return 0;
    return self->contexts.At(index);
}

// Makes the named context the current one.
int CmdCon__SelectContext(CConsole* self, const char* name) {
    VariableContext* context = CmdCon__FindContext(self, name);
    if (!context) return 0;
    self->current = context;
    return 1;
}

// Runs a text of commands, which end at a line end or ';'. Tabs become spaces and '/' becomes '\'. A '\' joins the
// next line to this one and is itself dropped.
int CmdCon__ExecuteText(CConsole* self, const S8* text) {
    int size = strlen((const char*)text) + 1;
    if (size > self->lineSize) {
        if (self->line) delete[] self->line;
        self->line = 0;
    }
    if (!self->line) {
        self->lineSize = size;
        self->line = new char[size];
        if (!self->line) return 0;
    }
    while (*text) {
        char* out = self->line;
        text = (const S8*)String__SkipWhitespace((const char*)text);
        while (*text != 0 && *text != '\n' && *text != ';') {
            if (*text != '\r' && *text != '\\') {
                if (*text == '\t') *out++ = ' ';
                else if (*text == '/') *out++ = '\\';
                else *out++ = *text;
            }
            if (*text != '\\') {
                text++;
            } else {
                text = (const S8*)String__SkipWhitespace((const char*)text + 1);
                while (*text == '\r' || *text == '\n') text++;
            }
        }
        *out = 0;
        String__TrimTrailingWhitespace(out);    // has no effect: out is the end of the line, not its start
        if (*self->line) CmdCon__ExecuteLine(self, self->line);
        if (*text == '\n' || *text == ';') text++;
    }
    return 1;
}

// Sets the directory of the .var files.
int CmdCon__SetDirectory(CConsole* self, const char* directory) {
    return CmdCon__AssignDirectoryString(self, directory, &self->directory);
}

// Sets the .var file of a context, which is created if it does not exist.
int CmdCon__SetContextScriptPath(CConsole* self, const char* contextName, const char* path) {
    VariableContext* context = CmdCon__GetOrCreateContext(self, contextName);
    if (!context) return 0;
    return VariableContext__SetScriptPath(context, path);
}

// Whether the .var file exists; an empty name stands for that of the current context. With packed files this reads the
// header of the next one, which must have that name.
int CmdCon__VarFileExists(CConsole* self, const char* name) {
    if (UsesPackedFiles()) {
        char* packedName;
        if (!PackedVars__IsFileNamed(name, &packedName)) return 0;
        int exists = PackedVars__FileExists();
        PackedVars__SkipFileRecord();
        return exists;
    }
    char path[kMaxPath];
    if (name[0]) CmdCon__BuildVarPath(self, name, path);
    else CmdCon__BuildVarPath(self, self->current->name, path);
    return File__Exists_801BF550(path);
}

// Runs a .var file; an empty name stands for that of the current context. Notifications are off meanwhile.
int CConsole__ExecFile(CConsole* self, const char* name) {
    char path[kMaxPath];
    if (UsesPackedFiles()) return PackedVars__ReadFile(name);
    if (*name != 0) CmdCon__BuildVarPath(self, name, path);
    else CmdCon__BuildVarPath(self, self->current->name, path);
    File* file = File__Open_801BF5C4(path, File::kRead, 0);
    if (!file) {
        CmdCon__PrintError(self, "Cannot open '%s' for executing.\n", path);
        return 0;
    }
    unsigned size = File__GetSize(file);
    char* text = new char[size + 1];
    if (!text) {
        CmdCon__PrintError(self, "Memory error executing '%s'.", name);
        File__Close(file, 3);
        return 0;
    }
    if ((unsigned)File__Read(file, text, size) != size) {
        CmdCon__PrintError(self, "File read error executing '%s'.", name);
        delete[] text;
        File__Close(file, 3);
        return 0;
    }
    text[size] = 0;
    File__Close(file, 3);
    CmdCon__PrintNotify(self, "Executing '%s'.", path);
    gVariableChanged = 0;
    int verbosity = self->verbosity;
    self->verbosity = VERBOSITY_ERROR;
    int result = CmdCon__ExecuteText(self, (const S8*)text);
    self->verbosity = verbosity;
    delete[] text;
    return result;
}

// Runs the .var file of a context. If there is no such context, the name is that of the file.
int CConsole__ExecVarFile(CConsole* self, const char* name) {
    VariableContext* context = CmdCon__FindContext(self, name);
    const char* path = name;
    if (context) path = context->scriptPath;
    return CConsole__ExecFile(self, path);
}

// Writes the variables of a context as a .var file, those that cannot be set as comments. The default is the file of the
// context, and a path that starts with "./" is relative to that file.
int CmdCon__SaveContext(CConsole* self, const char* contextName, const char* file) {
    VariableContext* context = CmdCon__FindContext(self, contextName);
    if (!context) return 0;
    char relative[kMaxPath];
    char path[kMaxPath];
    char value[kMaxValue + 1];
    int next;
    if (!file || !file[0]) {
        file = context->scriptPath;
        if (!file) file = contextName;
    } else if (file[0] == '.' && (file[1] == '/' || file[1] == '\\') && context->scriptPath) {
        strcpy(relative, context->scriptPath);
        for (int i = strlen(relative) - 1; i >= 0; i--) {
            char c = relative[i];
            if (c == '/' || c == '\\') {
                relative[i + 1] = 0;
                strcat(relative, file + 2);
                file = relative;
                break;
            }
        }
    }
    CmdCon__BuildVarPath(self, file, path);
    const char* fullPath = File__GetDataPath(path);
    int useGcnDirectory = File__GetUseGcnDataDir();
    File__SetUseGcnDataDir(0);
    File* stream = File__Open_801BF5C4(fullPath, File::kWrite, 1);
    File__SetUseGcnDataDir(useGcnDirectory);
    if (!stream) {
        CmdCon__PrintError(self, "Error creating '%s' for output.", fullPath);
        return 0;
    }
    File__Printf(stream, "# Generated script for '%s'\n", context->name);
    File__Printf(stream, "\n");
    File__Printf(stream, "context %s\n\n", context->name);
    next = 0;
    Variable* variable;
    while ((variable = VariableContext__NextVariable(context, &next)) != 0) {
        if (variable->flags & VAR_COMMAND) continue;
        if (variable->flags & VAR_NOT_SAVED) continue;
        bool ok = variable->GetAsString(value, kMaxValue) != 0;
        if (!ok) continue;
        if (variable->flags & VAR_NO_WRITE) File__Printf(stream, "# %s %s\n", variable->GetName(), value);
        else File__Printf(stream, "%s %s\n", variable->GetName(), value);
    }
    File__Printf(stream, "\nend\n");
    if (stream) File__Close(stream, 3);
    CmdCon__PrintNotify(self, "%s saved in '%s'.", context->name, fullPath);
    return 1;
}

// The functions from here to VarVector__Create bind a value of the game to a variable of the named context, which is created if
// it does not exist (see CmdCon__GetOrCreateContext). They return 0 if the context already has a variable with that name.

// Signed integer.
int VarInt__CreateSigned(CConsole* self, const char* context, const char* name, S32* target, int hex, int flags, int changeEvent,
                EventHandler* listener) {
    return VarInt__Create(self, context, name, target, hex, flags, 1, changeEvent, listener);
}

int VarInt__Create(CConsole* self, const char* contextName, const char* name, S32* target, int hex, int flags, int isSigned,
                int changeEvent, EventHandler* listener) {
    VariableContext* context = CmdCon__GetOrCreateContext(self, contextName);
    if (!context) return 0;
    VariableContext__AddTarget(context, target, name);
    if (UsesPackedFiles()) return 1;
    return AddVariable(context, new VarInt(flags, name, target, isSigned ^ 1, hex, changeEvent, listener));
}

int VarInt32__Create(CConsole* self, const char* contextName, const char* name, S32* target, int hex, int flags, int isSigned,
                int changeEvent, EventHandler* listener) {
    VariableContext* context = CmdCon__GetOrCreateContext(self, contextName);
    if (!context) return 0;
    VariableContext__AddTarget(context, target, name);
    if (UsesPackedFiles()) return 1;
    return AddVariable(context, new VarInt32(flags, name, target, isSigned ^ 1, hex, changeEvent, listener));
}

int VarInt8__Create(CConsole* self, const char* contextName, const char* name, U8* target, int hex, int flags, int isSigned,
                int changeEvent, EventHandler* listener) {
    VariableContext* context = CmdCon__GetOrCreateContext(self, contextName);
    if (!context) return 0;
    VariableContext__AddTarget(context, target, name);
    if (UsesPackedFiles()) return 1;
    return AddVariable(context, new VarInt8(flags, name, target, isSigned ^ 1, hex, changeEvent, listener));
}

// Float in one of the units of FloatUnit.
int VarRealUnit__CreateWithUnit(CConsole* self, const char* context, const char* name, F32* target, int unit, int flags, int changeEvent,
                EventHandler* listener) {
    float degrees;
    float inverseDegrees;
    switch (unit) {
    case UNIT_REAL:
        return VarRealUnit__Create(self, context, name, target, "real", VarConvert__Identity, VarConvert__Identity, flags,
                                   changeEvent, listener);
    case UNIT_INVERSE_REAL:
        return VarRealUnit__Create(self, context, name, target, "1/real", VarConvert__Reciprocal, VarConvert__Reciprocal, flags,
                                   changeEvent, listener);
    case UNIT_DEGREES:
        degrees = RADIANS_PER_DEGREE;
        return VarRealUnit__CreateScaled(self, context, name, target, "deg", VarConvert__Multiply, VarConvert__Divide,
                                         *(S32*)&degrees, flags, changeEvent, listener);
    case UNIT_INVERSE_DEGREES:
        inverseDegrees = RADIANS_PER_DEGREE;
        return VarRealUnit__CreateScaled(self, context, name, target, "1/deg", VarConvert__ScaledReciprocal, VarConvert__ScaledReciprocal,
                                         *(S32*)&inverseDegrees, flags, changeEvent, listener);
    }
    return 0;
}

// Float that is `scale` times the number in the text, or the inverse of that product.
int CConsole__BindFloat(float scale, CConsole* self, const char* context, const char* name, F32* target, int inverse,
                       int flags, int changeEvent, EventHandler* listener) {
    static char unitName[0x40];
    if (scale == 1.0f) {
        if (inverse)
            return VarRealUnit__Create(self, context, name, target, "1/real", VarConvert__Reciprocal, VarConvert__Reciprocal, flags,
                                       changeEvent, listener);
        return VarRealUnit__Create(self, context, name, target, "real", VarConvert__Identity, VarConvert__Identity, flags,
                                   changeEvent, listener);
    }
    if (scale == RADIANS_PER_DEGREE) {
        if (inverse)
            return VarRealUnit__CreateScaled(self, context, name, target, "1/deg", VarConvert__ScaledReciprocal, VarConvert__ScaledReciprocal,
                                             *(S32*)&scale, flags, changeEvent, listener);
        return VarRealUnit__CreateScaled(self, context, name, target, "deg", VarConvert__Multiply, VarConvert__Divide,
                                         *(S32*)&scale, flags, changeEvent, listener);
    }
    if (inverse) {
        sprintf(unitName, "*1/%g", scale);
        return VarRealUnit__CreateScaled(self, context, name, target, unitName, VarConvert__ScaledReciprocal, VarConvert__ScaledReciprocal,
                                         *(S32*)&scale, flags, changeEvent, listener);
    }
    sprintf(unitName, "*%g", scale);
    return VarRealUnit__CreateScaled(self, context, name, target, unitName, VarConvert__Multiply, VarConvert__Divide,
                                     *(S32*)&scale, flags, changeEvent, listener);
}

// Float that also keeps its reciprocal, in reals or degrees. The game does not use it, only its constants are left: this code
// is a guess.
int VarReal__DroppedCreate(CConsole* self, const char* contextName, const char* name, F32* target, F32* reciprocal, int unit,
                           int flags, int changeEvent, EventHandler* listener) {
    float scale;
    switch (unit) {
    case UNIT_REAL: scale = 1.0f; break;
    case UNIT_DEGREES: scale = RADIANS_PER_DEGREE; break;
    default: return 0;
    }
    VariableContext* context = CmdCon__GetOrCreateContext(self, contextName);
    if (!context) return 0;
    VariableContext__AddTarget(context, target, name);
    if (UsesPackedFiles()) return 1;
    return AddVariable(context, new VarReal(flags, name, target, reciprocal, scale, changeEvent, listener));
}

// Float with conversions of type VarConvertFn.
int VarRealUnit__Create(CConsole* self, const char* contextName, const char* name, F32* target, const char* unit,
                        void* toValue, void* toText, int flags, int changeEvent, EventHandler* listener) {
    VariableContext* context = CmdCon__GetOrCreateContext(self, contextName);
    if (!context) return 0;
    VariableContext__AddTarget(context, target, name);
    if (UsesPackedFiles()) return 1;
    // AddVariable written out: inlined it gives other code.
    Variable* variable = new VarRealUnit(flags, name, target, unit, toValue, toText, changeEvent, listener);
    if (!variable) return 0;
    if (!VariableContext__AddVariable(context, variable)) {
        delete variable;
        return 0;
    }
    return 1;
}

// Float with conversions of type VarScaleFn; scale holds the bits of a float.
int VarRealUnit__CreateScaled(CConsole* self, const char* contextName, const char* name, F32* target, const char* unit,
                              void* toValue, void* toText, int scale, int flags, int changeEvent, EventHandler* listener) {
    VariableContext* context = CmdCon__GetOrCreateContext(self, contextName);
    if (!context) return 0;
    VariableContext__AddTarget(context, target, name);
    if (UsesPackedFiles()) return 1;
    return AddVariable(context, new VarRealUnit(flags, name, target, unit, toValue, toText, scale, changeEvent, listener));
}

int VarBool__Create(CConsole* self, const char* contextName, const char* name, S32* target, int flags, int changeEvent,
                    EventHandler* listener) {
    VariableContext* context = CmdCon__GetOrCreateContext(self, contextName);
    if (!context) return 0;
    VariableContext__AddTarget(context, target, name);
    if (UsesPackedFiles()) return 1;
    return AddVariable(context, new VarBool(flags, name, target, changeEvent, listener));
}

int VarToggle__Create(CConsole* self, const char* contextName, const char* name, S32* target, int changeEvent,
                      EventHandler* listener) {
    VariableContext* context = CmdCon__GetOrCreateContext(self, contextName);
    if (!context) return 0;
    VariableContext__AddTarget(context, target, name);
    if (UsesPackedFiles()) return 1;
    return AddVariable(context, new VarToggle(name, target, changeEvent, listener));
}

// Text in a buffer of `size` characters.
int VarString__Create(CConsole* self, const char* contextName, const char* name, char* target, int size, int flags,
                int changeEvent, EventHandler* listener) {
    VariableContext* context = CmdCon__GetOrCreateContext(self, contextName);
    if (!context) return 0;
    VariableContext__AddTarget(context, target, name);
    if (UsesPackedFiles()) return 1;
    return AddVariable(context, new VarString(flags, name, target, size, changeEvent, listener));
}

// Vector, scaled to length 1 when it is set if `normalize` is not 0.
int VarVector__Create(CConsole* self, const char* contextName, const char* name, Vec3f* target, int normalize, int flags,
                int changeEvent, EventHandler* listener) {
    VariableContext* context = CmdCon__GetOrCreateContext(self, contextName);
    if (!context) return 0;
    VariableContext__AddTarget(context, target, name);
    if (UsesPackedFiles()) return 1;
    return AddVariable(context, new VarVector(flags, name, target, normalize, changeEvent, listener));
}

// Deletes all contexts except the global one, and the line buffer.
void CmdCon__RemoveAllContexts(CConsole* self) {
    int i = 0;
    while (i < self->contexts.Count()) {
        if (self->contexts.At(i)->checkTargets) i++;
        else self->contexts.Delete(i);
    }
    if (self->line) delete[] self->line;
    self->line = 0;
    self->lineSize = 0;
}

void CmdCon__Output(CConsole* self, const char* text) {
    ConsoleOutput* output = self->output;
    if (output) output->Print(text);
}

// Prints a text if the console is verbose enough for its level.
void CmdCon__PrintLevel(CConsole* self, int level, const char* text) {
    if (level <= self->verbosity) CmdCon__Output(self, text);
}

void CmdCon__VPrint(CConsole* self, int level, const char* format, va_list args) {
    char text[0x400];
    vsprintf(text, format, args);
    CmdCon__PrintLevel(self, level, text);
}

// Index of a context, -1 if there is none with that name.
int CmdCon__FindContextIndex(CConsole* self, const char* name) {
    for (int i = 0; i < self->contexts.Count(); i++)
        if (!strcasecmp(name, self->contexts.At(i)->name)) return i;
    return -1;
}

// Called after a context was added.
void CmdCon__OnContextAdded(CConsole*) {}

// Runs one line: a comment, a command, or a variable as "[context.]name [value]". The result is that of the command.
int CmdCon__ExecuteLine(CConsole* self, const char* line) {
    if (line[0] == '#') return 1;
    char command[kMaxToken + 1];
    char context[kMaxToken + 1];
    S32 hasContext;
    line = String__ReadToken(line, " ", command, kMaxToken, 0);
    for (int i = 0; i < self->commandCount; i++)
        if (!strcasecmp(command, self->commands[i].name))
            return RunCommand(self, &self->commands[i], command, line);
    const char* name = String__ReadToken(command, ".", context, kMaxToken, &hasContext);
    if (hasContext) CmdCon__ExecuteVariable(self, context, name, line);
    else CmdCon__ExecuteVariable(self, 0, command, line);
    return 1;
}

// The commands. Each gets the rest of its line, without leading blanks.

int Cmd_exec(CConsole* self, const char* command, const char* file) { return CConsole__ExecFile(self, file); }

int Cmd_global(CConsole* self) {
    self->current = GlobalContext(self);
    CmdCon__PrintNotify(self, "Setting global context.");
    return 1;
}

// Without a name it prints the current context.
int Cmd_context(CConsole* self, const char* command, const char* name) {
    if (!name[0]) {
        if (self->current == GlobalContext(self)) CmdCon__Print(self, "Global context.");
        else CmdCon__Print(self, "Context '%s'.", self->current->name);
        return 1;
    }
    int found = CmdCon__SelectContext(self, name);
    if (found) CmdCon__PrintNotify(self, "Setting context '%s'.", name);
    else CmdCon__PrintError(self, "Unknown context '%s'.", name);
    return found;
}

// Last command of a .var file: back to the global context.
int Cmd_end(CConsole* self) {
    CmdCon__PrintNotify(self, "Setting global context.");
    self->current = GlobalContext(self);
    return 1;
}

// Without an argument it prints the setting.
int CmdCon__Verbosity(CConsole* self, const char* command, const char* setting) {
    if (!setting[0]) {
        int verbosity = self->verbosity;
        if (verbosity == VERBOSITY_NONE) CmdCon__Print(self, "Verbosity = 'none'.");
        else if (verbosity == VERBOSITY_ERROR) CmdCon__Print(self, "Verbosity = 'error'.");
        else if (verbosity == VERBOSITY_NOTIFY) CmdCon__Print(self, "Verbosity = 'notify'.");
        else CmdCon__Print(self, "Verbosity = 'debug'.");
    } else if (!strcasecmp(setting, "none")) {
        self->verbosity = VERBOSITY_NONE;
        CmdCon__PrintNotify(self, "Verbosity = 'none'.");
    } else if (!strcasecmp(setting, "error")) {
        self->verbosity = VERBOSITY_ERROR;
        CmdCon__PrintNotify(self, "Verbosity = 'error'.");
    } else if (!strcasecmp(setting, "notify")) {
        self->verbosity = VERBOSITY_NOTIFY;
        CmdCon__PrintNotify(self, "Verbosity = 'notify'.");
    } else if (!strcasecmp(setting, "debug")) {
        self->verbosity = VERBOSITY_DEBUG;
        CmdCon__PrintNotify(self, "Verbosity = 'debug'.");
    } else {
        CmdCon__PrintError(self, "'%s' is an invalid verbosity setting.", setting);
    }
    return 1;
}

int CmdCon__Help(CConsole* self) {
    CmdCon__Print(self, "Commmads:");
    for (int i = 0; i < self->commandCount; i++)
        CmdCon__Print(self, "%s %s", self->commands[i].name, self->commands[i].help);
    CmdCon__Print(self, " ");
    return 1;
}

int Cmd_contexts(CConsole* self) {
    CmdCon__Print(self, "Contexts:");
    for (int i = 0; i < self->contexts.Count(); i++)
        CmdCon__Print(self, "    %s %s", self->contexts.At(i)->name,
                      self->contexts.At(i) == self->current ? "\t(active)" : "");
    CmdCon__Print(self, "done.");
    return 1;
}

// Prints the variables of the named or the current context with their types and values.
int Cmd_list(CConsole* self, const char* command, const char* contextName) {
    VariableContext* previous = self->current;
    if (contextName[0] && !CmdCon__SelectContext(self, contextName)) {
        CmdCon__PrintError(self, "Unknown variable context '%s'.", contextName);
        return 0;
    }
    CmdCon__Print(self, "Variables in %s:", self->current->name);
    CmdCon__Print(self, "Bound script: %s", self->current->scriptPath ? self->current->scriptPath : "<none>");
    char value[kMaxValue + 1];
    int next = 0;
    Variable* variable;
    while ((variable = VariableContext__NextVariable(self->current, &next)) != 0) {
        const char* type;
        if (variable->flags & VAR_NO_READ) {
            type = variable->GetTypeName();
            CmdCon__Print(self, "    [%s] %s (write only)", type, variable->GetName());
            continue;
        }
        bool ok = variable->GetAsString(value, kMaxValue) != 0;
        if (!ok) {
            type = variable->GetTypeName();
            CmdCon__Print(self, "    [%s] %s (error)", type, variable->GetName());
        } else if (variable->flags & VAR_COMMAND) {
            type = variable->GetTypeName();
            CmdCon__Print(self, "    [%s] %s = %s (command)", type, variable->GetName(), value);
        } else {
            type = variable->GetTypeName();
            CmdCon__Print(self, "    [%s] %s = %s", type, variable->GetName(), value);
        }
    }
    CmdCon__Print(self, "done.");
    self->current = previous;
    return 1;
}

int Cmd_save(CConsole* self, const char* command, const char* file) {
    return CmdCon__SaveContext(self, self->current->name, file);
}

// The text is used as a format.
int Cmd_echo(CConsole* self, const char* command, const char* text) {
    CmdCon__Print(self, text);
    return 1;
}

// Prints a variable, or sets it if there is a value. The value can be the name of another variable, "[context.]name". A
// variable that is not in the context is looked up in the global one. A name that belongs to a context instead makes that
// the current context.
int CmdCon__ExecuteVariable(CConsole* self, const char* contextName, const char* name, const char* value) {
    VariableContext* previous = self->current;
    char sourceContextName[kMaxToken + 1];
    char text[kMaxValue + 1];
    S32 hasContext;
    if (contextName) {
        if (!contextName[0]) {
            self->current = self->contexts.At(0);
        } else if (!CmdCon__SelectContext(self, contextName)) {
            CmdCon__PrintNotify(self, "Unknown variable context '%s'.", contextName);
            return 0;
        }
    }
    Variable* variable = VariableContext__FindVariable(self->current, name);
    if (!variable) {
        variable = VariableContext__FindVariable(self->contexts.At(0), name);
        if (!variable) {
            if (CmdCon__SelectContext(self, name)) {
                CmdCon__PrintNotify(self, "Setting context '%s'.", name);
                return 1;
            }
            CmdCon__PrintNotify(self, "Unknown variable '%s'.", name);
            self->current = previous;
            return 0;
        }
    }
    if ((value && value[0]) || (variable->flags & VAR_COMMAND)) {
        if (variable->flags & VAR_NO_WRITE) {
            CmdCon__PrintError(self, "'%s' is read only.", name);
            self->current = previous;
            return 0;
        }
        const char* sourceName = String__ReadToken(value, ".", sourceContextName, kMaxToken, &hasContext);
        VariableContext* sourceContext;
        if (!hasContext) {
            sourceContext = self->current;
            sourceName = value;
        } else if (sourceContextName[0]) {
            sourceContext = CmdCon__FindContext(self, sourceContextName);
        } else {
            sourceContext = self->contexts.At(0);
        }
        Variable* source = sourceContext ? VariableContext__FindVariable(sourceContext, sourceName) : 0;
        int done;
        if (!source || (source->flags & VAR_NO_READ) || !source->GetAsString(text, kMaxValue))
            done = variable->SetFromString(value);
        else done = variable->SetFromString(text);
        if (!done) {
            CmdCon__PrintError(self, "Error setting '%s' to '%s'.", name, value);
            self->current = previous;
            return 0;
        }
        variable->PostChangeEvent();
        if (!(variable->flags & VAR_QUIET)) {
            bool ok = variable->GetAsString(text, kMaxValue) != 0;
            if (!ok) {
                CmdCon__PrintError(self, "Error getting value for '%s'.", name);
                self->current = previous;
                return 0;
            }
            if (contextName) CmdCon__PrintNotify(self, "%s.%s = %s", contextName, name, text);
            else CmdCon__PrintNotify(self, "%s = %s", name, text);
        }
        gVariableChanged = 1;
    } else {
        if (variable->flags & VAR_NO_READ) {
            CmdCon__PrintError(self, "'%s' is write only.", name);
            self->current = previous;
            return 0;
        }
        // Bug: this is the size of the other buffer, this one has only 0x100 characters.
        bool ok = variable->GetAsString(sourceContextName, kMaxValue) != 0;
        if (!ok) {
            CmdCon__PrintError(self, "Error getting value for '%s'.", name);
            self->current = previous;
            return 0;
        }
        if (contextName) CmdCon__Print(self, "%s.%s = %s", contextName, name, sourceContextName);
        else CmdCon__Print(self, "%s = %s", name, sourceContextName);
    }
    self->current = previous;
    return 1;
}

// Copies the text up to a delimiter to out, at most max characters and a terminator. Returns the text after the delimiter
// and any blanks. The output delimited, which may be null, tells whether a delimiter was found.
const char* String__ReadToken(const char* text, const char* delimiters, char* out, int max, S32* delimited) {
    const char* p = String__SkipWhitespace(text);
    while ((S8)*p && !String__IsCharInSet((S8)*p, delimiters) && max > 0) {
        *out++ = *p++;
        max--;
    }
    *out = 0;
    int found = String__IsCharInSet((S8)*p, delimiters);
    if (delimited) *delimited = found;
    if (found) p++;
    return String__SkipWhitespace(p);
}

int String__IsCharInSet(int c, const char* set) {
    for (; *set; set++)
        if ((S8)*set == c) return 1;
    return 0;
}

// Skips spaces and tabs.
const char* String__SkipWhitespace(const char* text) {
    while ((S8)*text == ' ' || (S8)*text == '\t') text++;
    return text;
}

// Removes spaces and tabs at the end.
void String__TrimTrailingWhitespace(char* text) {
    int length = strlen(text);
    char* end = (char*)(length + (unsigned)text);     // the sum in this order; &text[length] swaps the operands
    while (length > 0 && String__IsCharInSet((S8)end[-1], " \t")) {
        *--end = 0;
        length--;
    }
}

// Context by name, created if it does not exist. Null stands for the global context, an empty name for the current one.
VariableContext* CmdCon__GetOrCreateContext(CConsole* self, const char* name) {
    VariableContext* context;
    if (!name) context = self->contexts.Get(0);
    else if (!name[0]) context = self->current;
    else context = CmdCon__FindContext(self, name);
    if (context) return context;
    context = new VariableContext(name, 0);
    if (!CmdCon__AddContext(self, context)) {
        delete context;
        return 0;
    }
    return context;
}

// Replaces a directory with a copy of the text, without blanks around it and with a '\' at the end. Null clears it.
int CmdCon__AssignDirectoryString(CConsole* self, const char* directory, GP(char)* out) {
    if (*out) delete[] *out;
    *out = 0;
    if (!directory) return 1;
    while (*directory == ' ') directory++;
    if (!*directory) return 0;
    *out = new char[strlen(directory) + 2];
    if (!*out) return 0;
    strcpy(*out, directory);
    String__TrimTrailingWhitespace(*out);
    if ((*out)[strlen(*out) - 1] != '\\') strcat(*out, "\\");
    return 1;
}

// Puts the directory of the console before a name without one, and ".var" after a name without an extension.
void CmdCon__BuildVarPath(CConsole* self, const char* name, char* out) {
    if (Path__HasDirectorySeparator(name) || !self->directory) {
        strcpy(out, name);
    } else {
        strcpy(out, self->directory);
        strcat(out, name);
    }
    String__TrimTrailingWhitespace(out);
    int start = strlen(out) - 5;
    if (start < 0) start = 0;
    for (char* p = out + start; *p; p++)
        if (*p == '.') return;
    strcat(out, ".var");
}

// Whether there is a '\' before the last character.
int Path__HasDirectorySeparator(const char* path) {
    int last = strlen(path) - 1;
    if (last <= 0) return 0;
    for (int i = 0; i < last; i++)
        if (path[i] == '\\') return 1;
    return 0;
}
}

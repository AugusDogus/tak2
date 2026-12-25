/*
 * A small XML reader. No public release of it is known: the only other game found to contain it is Dragon Ball Z:
 * Sagas, also by Avalanche Software. Written from the retail code for this project (GPL-3.0), with several functions
 * adapted from github.com/thebabyhippo303/dbzsagas-decomp (src/Xml, CC0-1.0). All names are descriptive, not original.
 */

typedef unsigned char u8;
typedef unsigned int u32;
typedef __SIZE_TYPE__ size_t;

typedef struct XmlAttribute {
    char* name;
    char* value;
    struct XmlAttribute* next;
} XmlAttribute;

#define XML_HAS_CHILDREN 0x01
#define XML_HAS_TEXT 0x02
#define XML_IS_ROOT 0x40
#define XML_POOLED 0x80

typedef struct XmlNode {
    char* name;
    u8 flags;
    char* text;
    struct XmlNode* child;
    union {
        struct XmlNode* parent;
        struct XmlBlock* blocks; /* XML_IS_ROOT: the memory of the whole document */
    } u;
    XmlAttribute* attributes;
    struct XmlNode* next;
} XmlNode;

typedef struct XmlBlock {
    int size;
    int used;
    struct XmlBlock* next;
} XmlBlock;

typedef struct XmlString {
    char* text;
    struct XmlString* next;
    struct XmlString* prev;
} XmlString;

void* memset(void*, int, size_t);
char* strcpy(char*, const char*);
char* strncpy(char*, const char*, size_t);
size_t strlen(const char*);
int strcmp(const char*, const char*);
int strncmp(const char*, const char*, size_t);
void* MemAlloc(int size, int align); /* heap allocate */
void MemFree(void*);                /* heap free */

extern const char _ctype_[];
#define isalnum(c) ((_ctype_ + 1)[(unsigned)(c)] & 7)
#define isspace(c) ((_ctype_ + 1)[(unsigned)(c)] & 8)

#define XML_BLOCK_SIZE 5000
#define XML_MAX_STRING 512

/* Constants of functions that are not in retail. By the strings, one looked at the ending of a file name and another
 * read a vector from the attributes of a node. They were literals, which are never small data. */
#define RODATA __attribute__((section(".rodata")))
RODATA const char kXmlExtension[] = ".XML";
RODATA const char kDatabaseExtension[] = ".dbx";
RODATA const char kXmlThousand[] = "1000";
RODATA const double kXmlZero = 0.0;
RODATA const char kAttributeX[] = "x";
RODATA const char kAttributeY[] = "y";
RODATA const char kAttributeZ[] = "z";
RODATA const char kAttributeW[] = "w";

static XmlString sStrings = {0, &sStrings, &sStrings};
static char* sBuffer = 0;
static int sPoolStrings = 1;
static int sElementClosed = 0;
static XmlBlock* sFirstBlock;
static XmlBlock* sBlock;

static XmlNode* XmlParseElement(XmlNode* parent, u8** text, u32 size);
static void XmlAddBlock(void);
static void* XmlAlloc(int size);
static char* XmlInternSubstring(u8* text, u32 length);
static void XmlFreeBlocks(XmlBlock* block);

static int XmlIsNameChar(int c) {
    if (isalnum(c) || c == '_') return 1;
    return 0;
}

static int XmlTextLength(u8* text, u32 size) {
    u8* p = text;
    while ((u32)(p - text) < size && *p != '<') p++;
    return p - text;
}

static u32 XmlNameLength(u8* text, u32 size) {
    u8* p = text;
    while ((u32)(p - text) < size && XmlIsNameChar(*p)) p++;
    return p - text;
}

static int XmlQuotedLength(u8* text, u32 size) {
    u8* p = text + 1;
    while ((u32)(p - text) < size) {
        if (*p == *text) return p - text - 1;
        p++;
    }
    return 0;
}

static int XmlParseName(u8* text, u32 size, char** name) {
    u8* p = text;
    while ((u32)(p - text) < size && XmlIsNameChar(*p)) p++;
    *name = XmlInternSubstring(text, p - text);
    return p - text;
}

static int XmlParseQuoted(u8* text, u32 size, char** value) {
    int length = XmlQuotedLength(text, size);
    u8* end = text + (length + 2);
    *value = XmlInternSubstring(text + 1, length);
    return end - text;
}

static int XmlParseAttribute(XmlAttribute** attribute, u8* text, u32 size) {
    u8* p = text;
    while ((u32)(p - text) < size) {
        if (!isspace(*p)) {
            *attribute = XmlAlloc(sizeof(XmlAttribute));
            memset(*attribute, 0, sizeof(XmlAttribute));
            p += XmlParseName(p, size - (p - text), &(*attribute)->name);
            p++; /* '=' */
            p += XmlParseQuoted(p, size - (p - text), &(*attribute)->value);
            return p - text;
        }
        p++;
    }
    *attribute = 0;
    return p - text;
}

static int XmlParseAttributes(XmlNode* node, u8* text, u32 size) {
    u8* p = text;
    while ((u32)(p - text) < size && *p != '>' && *p != '/' && p[1] != '>') {
        if (isspace(*p)) {
            p++;
        } else {
            XmlAttribute* attribute = 0;
            p += XmlParseAttribute(&attribute, p, size - (p - text));
            if (attribute) {
                XmlAttribute* last = 0;
                XmlAttribute* a = node->attributes;
                while (a) {
                    last = a;
                    a = a->next;
                }
                if (last) {
                    last->next = attribute;
                    attribute->next = 0;
                } else {
                    attribute->next = node->attributes;
                    node->attributes = attribute;
                }
            }
        }
    }
    return p - text;
}

/* Length of a "<? ... ?>" */
static int XmlSkipInstruction(u8* text, u32 size) {
    u8* p = text + 2;
    while ((u32)(p - text) < size) {
        if (p[0] == '?' && p[1] == '>') {
            p += 2;
            return p - text;
        }
        p++;
    }
    return 0;
}

static int XmlParseEndTag(XmlNode* node, u8* text, u32 size) {
    u8* p = text;
    while ((u32)(p - text) < size) {
        if (isspace(*p)) {
            p++;
        } else if (p[0] == '<' && p[1] == '/') {
            p += 2;
        } else if (!isalnum(*p)) {
            if (*p == '>') {
                p++;
                return p - text;
            }
        } else {
            int length = strlen(node->name);
            if (strncmp(node->name, (char*)p, length)) break;
            p += length;
        }
    }
    return -1;
}

static int XmlParseStartTag(XmlNode* node, u8* text, u32 size) {
    u8* p = text + 1;
    int length = XmlNameLength(p, size - 1);
    node->name = XmlInternSubstring(p, length);
    p += length;
    while ((u32)(p - text) < size) {
        if (p[0] == '/' && p[1] == '>') {
            p += 2;
            sElementClosed = 1;
            return p - text;
        }
        if (*p == '>') {
            p++;
            return p - text;
        }
        if (isspace(*p)) p += XmlParseAttributes(node, p, size - (p - text));
    }
    return 0;
}

static int XmlParseContent(XmlNode* node, u8* text, u32 size) {
    u8* p = text;
    while ((u32)(p - text) < size) {
        if (isspace(*p)) {
            p++;
        } else if (*p == '<') {
            if (p[1] == '/') return p - text;
            if (p[1] == '?') {
                p += XmlSkipInstruction(p, size - (p - text));
            } else {
                XmlParseElement(node, &p, size);
                node->flags |= XML_HAS_CHILDREN;
            }
        } else {
            int length = XmlTextLength(p, size);
            node->text = XmlInternSubstring(p, length);
            node->flags |= XML_HAS_TEXT;
            p += length;
        }
    }
    return 0;
}

static XmlNode* XmlParseElement(XmlNode* parent, u8** text, u32 size) {
    XmlNode* node = 0;
    u8* p = *text;
    while ((u32)(p - *text) < size) {
        if (isspace(*p)) {
            p++;
        } else if (p[0] == '<' && p[1] == '?') {
            p += XmlSkipInstruction(p, size - (p - (u8*)text)); /* sic: not *text */
        } else if (node && p[0] == '<' && p[1] == '/') {
            p += XmlParseEndTag(node, p, size - (p - *text));
            *text = p;
            return node;
        } else if (!node && p[0] == '<' && p[1] != '/') {
            int length;
            node = XmlAlloc(sizeof(XmlNode));
            memset(node, 0, sizeof(XmlNode));
            node->u.parent = parent;
            if (sPoolStrings) node->flags |= XML_POOLED;
            if (parent) {
                XmlNode* last = 0;
                XmlNode* n = node->child; /* sic: not parent->child, so children are added in front */
                while (n) {
                    last = n;
                    n = n->next;
                }
                if (last) {
                    last->next = node;
                    node->next = 0;
                } else {
                    node->next = parent->child;
                    parent->child = node;
                }
            }
            sElementClosed = 0;
            p += XmlParseStartTag(node, p, size - (p - *text));
            if (!sElementClosed) {
                length = XmlParseContent(node, p, size - (p - *text));
            } else {
                length = -1;
            }
            if (length < 0) length = 0;
            if (sElementClosed) {
                sElementClosed = 0;
                *text = p;
                return node;
            }
            p += length;
        }
    }
    return 0;
}

/* Parses a document. With poolStrings, equal strings share their memory. Returns the root, or 0. */
XmlNode* XmlParse(u8* text, u32 size, int poolStrings) {
    XmlNode* root;
    sStrings.next = &sStrings;
    sStrings.prev = &sStrings;
    sStrings.text = 0;
    sBlock = 0;
    sPoolStrings = poolStrings;
    XmlAddBlock();
    if (!sBlock) return 0;
    sFirstBlock = sBlock;
    sBuffer = XmlAlloc(XML_MAX_STRING);
    root = XmlParseElement(0, &text, size);
    if (root) {
        root->flags |= XML_IS_ROOT;
        root->u.blocks = sFirstBlock;
    } else {
        XmlFreeBlocks(sFirstBlock);
    }
    return root;
}

static void XmlAddBlock(void) {
    XmlBlock* block = MemAlloc(XML_BLOCK_SIZE, 8);
    block->size = XML_BLOCK_SIZE;
    block->used = sizeof(XmlBlock);
    block->next = 0;
    if (sBlock) sBlock->next = block;
    sBlock = block;
}

static void* XmlAlloc(int size) {
    char* p;
    if (sBlock->size - sBlock->used < size) XmlAddBlock();
    p = (char*)sBlock + sBlock->used;
    sBlock->used = (sBlock->used + size + 3) & ~3;
    return p;
}

static char* XmlAddString(char* text) {
    u32 size;
    XmlString* string = XmlAlloc(sizeof(XmlString));
    string->next = &sStrings;
    string->prev = sStrings.prev;
    string->prev->next = string;
    sStrings.prev = string;
    size = strlen(text) + 1;
    string->text = XmlAlloc(size);
    memset(string->text, 0, size);
    strcpy(string->text, text);
    return string->text;
}

static char* XmlFindString(char* text) {
    XmlString* string;
    for (string = sStrings.next; string != &sStrings; string = string->next) {
        if (strcmp(string->text, text) == 0) return string->text;
    }
    return 0;
}

static char* XmlIntern(char* text);

static char* XmlInternSubstring(u8* text, u32 length) {
    strncpy(sBuffer, (char*)text, length);
    sBuffer[length] = 0;
    return XmlIntern(sBuffer);
}

static char* XmlCopyString(char* text);

static char* XmlIntern(char* text) {
    char* string;
    if (!sPoolStrings) return XmlCopyString(text);
    string = XmlFindString(text);
    if (!string) string = XmlAddString(text);
    return string;
}

static char* XmlCopyString(char* text) {
    int length = strlen(text);
    char* copy = XmlAlloc(length + 1);
    strncpy(copy, text, length);
    copy[length] = 0;
    return copy;
}

void XmlFree(XmlNode* root) {
    if (root && (root->flags & XML_IS_ROOT)) XmlFreeBlocks(root->u.blocks);
}

static void XmlFreeBlocks(XmlBlock* block) {
    while (block) {
        XmlBlock* next = block->next;
        MemFree(block);
        block = next;
    }
}

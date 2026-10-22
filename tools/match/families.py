import os, sys
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from famlib import *
PRO=['stwu r1, #(r1)','mflr r0','stw r0, #(r1)']
EPI=['lwz r0, #(r1)','mtlr r0','addi r1, r1, #','blr']
def ext(*names):  # extern "C" declarations
    return 'extern "C" {\n'+''.join(names)+'}\n'
FAM={}
def fam(name, lines):
    def deco(t): FAM[name]=(lines,t); return t
    return deco

@fam('call_wrapper', PRO+['bl SYM']+EPI)
def _(fn,c):
    _,_,g,_,_=c
    return ext(f'void {g}(void);\n')+f'extern "C" void {fn}(void) {{ {g}(); }}\n'

@fam('call_field', PRO+['lwz r3, #(r3)','bl SYM']+EPI)
def _(fn,c):
    _,_,off,g,_,_=c
    return HDR+ext(f'void {g}(int);\n')+f'extern "C" void {fn}(char* p) {{ {g}(F(int, p, {off:#x})); }}\n'

@fam('call_member_addr', PRO+['addi r3, r3, #','bl SYM']+EPI)
def _(fn,c):
    _,_,off,g,_,_=c
    return ext(f'void {g}(char*);\n')+f'extern "C" void {fn}(char* p) {{ {g}(p + {off:#x}); }}\n'

@fam('call_arg3', PRO+['mr r3, r5','bl SYM']+EPI)
def _(fn,c):
    _,_,g,_,_=c
    return ext(f'void {g}(int);\n')+f'extern "C" void {fn}(int a, int b, int c) {{ {g}(c); }}\n'

@fam('set_const', ['li r0, #','stw r0, #(r3)','blr'])
def _(fn,c):
    v,off=c
    return HDR+f'extern "C" void {fn}(char* p) {{ F(int, p, {off:#x}) = {v}; }}\n'

@fam('set_int', ['stw r4, #(r3)','blr'])
def _(fn,c):
    (off,)=c
    return HDR+f'extern "C" void {fn}(char* p, int v) {{ F(int, p, {off:#x}) = v; }}\n'

@fam('set_float', ['stfs f1, #(r3)','blr'])
def _(fn,c):
    (off,)=c
    return HDR+f'extern "C" void {fn}(char* p, float v) {{ F(float, p, {off:#x}) = v; }}\n'

@fam('set_int2', ['stw r4, #(r3)','stw r5, #(r3)','blr'])
def _(fn,c):
    a,b=c
    return HDR+f'extern "C" void {fn}(char* p, int x, int y) {{ F(int, p, {a:#x}) = x; F(int, p, {b:#x}) = y; }}\n'

@fam('global_addr', ['lis r3, SYM@ha','addi r3, r3, SYM@l','blr'])
def _(fn,c):
    s,s2=c
    if s!=s2: return None
    return ext(f'extern char {s}[];\n')+f'extern "C" char* {fn}(void) {{ return {s}; }}\n'

@fam('global_set_abs', ['lis r9, SYM@ha','stw r3, SYM@l(r9)','blr'])
def _(fn,c):
    s,s2=c
    if s!=s2: return None
    return ext(f'extern int {s}[];\n')+f'extern "C" void {fn}(int v) {{ {s}[0] = v; }}\n'

@fam('global_get_sda', ['lwz r3, SYM@sda21(r0)','blr'])
def _(fn,c):
    (s,)=c
    return ext(f'extern int {s};\n')+f'extern "C" int {fn}(void) {{ return {s}; }}\n'

@fam('global_set_sda', ['stw r3, SYM@sda21(r0)','blr'])
def _(fn,c):
    (s,)=c
    return ext(f'extern int {s};\n')+f'extern "C" void {fn}(int v) {{ {s} = v; }}\n'

PRO2=['stwu r1, #(r1)','mflr r0','stmw r30, #(r1)','stw r0, #(r1)']
EPI2=['lwz r0, #(r1)','mtlr r0','lmw r30, #(r1)','addi r1, r1, #','blr']
def vclass(name, pad, slot, args=''):
    if pad < 0 or slot < 0: return None
    v=''.join(f'    virtual void v{i}();\n' for i in range(slot))
    pd=f'    char pad[{pad:#x}];\n' if pad else ''
    return f'struct {name} {{\n{pd}{v}    virtual void v{slot}({args});\n}};\n'

@fam('dtor_delete', PRO+['lis r9, SYM@ha','andi. r0, r4, #','addi r9, r9, SYM@l','stw r9, #(r3)','beq LBL','bl SYM','LABEL']+EPI)
def _(fn,c):
    _,_,vt,m,vt2,off,dl,_,_=c
    if vt!=vt2: return None
    return HDR+ext(f'void {dl}(void*);\n',f'extern char {vt}[];\n')+f'extern "C" void {fn}(char* self, int flags) {{\n    F(void*, self, {off:#x}) = {vt};\n    if (flags & {m}) {dl}(self);\n}}\n'

@fam('dtor_base_delete', ['stwu r1, #(r1)','mflr r0','stmw r30, #(r1)','stw r0, #(r1)','lis r9, SYM@ha','mr r31, r3','addi r9, r9, SYM@l','mr r30, r4','stw r9, #(r31)','bl SYM','andi. r0, r30, #','beq LBL','mr r3, r31','bl SYM','LABEL']+EPI2)
def _(fn,c):
    _,_,_,vt,vt2,off,base,m,dl,_,_,_=c
    if vt!=vt2: return None
    return HDR+ext(f'void {base}(void*);\n',f'void {dl}(void*);\n',f'extern char {vt}[];\n')+f'extern "C" void {fn}(char* self, int flags) {{\n    F(void*, self, {off:#x}) = {vt};\n    {base}(self);\n    if (flags & {m}) {dl}(self);\n}}\n'

@fam('dtor_base', PRO+['lis r9, SYM@ha','mr r11, r3','addi r9, r9, SYM@l','stw r9, #(r11)','bl SYM']+EPI)
def _(fn,c):
    _,_,vt,vt2,off,base,_,_=c
    if vt!=vt2: return None
    return HDR+ext(f'void {base}(void*);\n',f'extern char {vt}[];\n')+f'extern "C" void {fn}(char* self) {{\n    F(void*, self, {off:#x}) = {vt};\n    {base}(self);\n}}\n'

@fam('member_delete', ['stwu r1, #(r1)','mflr r0','stmw r30, #(r1)','stw r0, #(r1)','mr r31, r3','mr r30, r4','bl SYM','andi. r0, r30, #','beq LBL','mr r3, r31','bl SYM','LABEL']+EPI2)
def _(fn,c):
    _,_,_,g,m,dl,_,_,_=c
    return ext(f'void {g}(void*);\n',f'void {dl}(void*);\n')+f'extern "C" void {fn}(void* self, int flags) {{\n    {g}(self);\n    if (flags & {m}) {dl}(self);\n}}\n'

@fam('call_if_flag', PRO+['andi. r0, r4, #','beq LBL','bl SYM','LABEL']+EPI)
def _(fn,c):
    _,_,m,g,_,_=c
    return ext(f'void {g}(void*);\n')+f'extern "C" void {fn}(void* self, int flags) {{ if (flags & {m}) {g}(self); }}\n'

@fam('vcall', PRO+['lwz r9, #(r3)','lha r0, #(r9)','lwz r9, #(r9)','add r3, r3, r0','mtlr r9','blrl']+EPI)
def _(fn,c):
    _,_,vp,d,d2,_,_=c
    if d2!=d+4 or d%8: return None
    k=v=vclass('V',vp,d//8-1)
    if not k: return None
    return v+f'extern "C" void {fn}(V* o) {{ o->v{d//8-1}(); }}\n'

@fam('vcall_field', PRO+['lwz r3, #(r3)','lwz r9, #(r3)','lha r0, #(r9)','lwz r9, #(r9)','add r3, r3, r0','mtlr r9','blrl']+EPI)
def _(fn,c):
    _,_,off,vp,d,d2,_,_=c
    if d2!=d+4 or d%8: return None
    v=vclass('V',vp,d//8-1)
    if not v: return None
    return HDR+v+f'extern "C" void {fn}(char* p) {{ F(V*, p, {off:#x})->v{d//8-1}(); }}\n'

@fam('sum_of_calls', ['stwu r1, #(r1)','mflr r0','stmw r29, #(r1)','stw r0, #(r1)','mr r30, r3','bl SYM','mr r29, r3','mr r3, r30','bl SYM','add r3, r29, r3','lwz r0, #(r1)','mtlr r0','lmw r29, #(r1)','addi r1, r1, #','blr'])
def _(fn,c):
    _,_,_,g,h,_,_,_=c
    return ext(f'int {g}(void*);\n',f'int {h}(void*);\n')+f'extern "C" int {fn}(void* a) {{ return {g}(a) + {h}(a); }}\n'

@fam('call_const_arg2', PRO+['li r4, #','bl SYM']+EPI)
def _(fn,c):
    _,_,n,g,_,_=c
    return ext(f'void {g}(void*, int);\n')+f'extern "C" void {fn}(void* a) {{ {g}(a, {n}); }}\n'

@fam('call_swap_const', PRO+['mr r4, r3','li r3, #','bl SYM']+EPI)
def _(fn,c):
    _,_,n,g,_,_=c
    return ext(f'void {g}(int, void*);\n')+f'extern "C" void {fn}(void* a) {{ {g}({n}, a); }}\n'

@fam('call_swap_const_then', PRO+['mr r4, r3','li r3, #','bl SYM','bl SYM']+EPI)
def _(fn,c):
    _,_,n,g,h,_,_=c
    return ext(f'void {g}(int, void*);\n',f'void {h}(void);\n')+f'extern "C" void {fn}(void* a) {{ {g}({n}, a); {h}(); }}\n'

@fam('call_insert_const', PRO+['mr r5, r4','li r4, #','bl SYM']+EPI)
def _(fn,c):
    _,_,n,g,_,_=c
    return ext(f'void {g}(void*, int, int);\n')+f'extern "C" void {fn}(void* a, int b) {{ {g}(a, {n}, b); }}\n'

@fam('call_const32', PRO+['li r4, #','li r3, #','ori r4, r4, #','bl SYM']+EPI)
def _(fn,c):
    _,_,hi,a,lo,g,_,_=c
    val=(hi & 0xffffffff) | lo
    return ext(f'void {g}(int, unsigned int);\n')+f'extern "C" void {fn}(void) {{ {g}({a}, {val:#x}u); }}\n'

@fam('call_fieldfield_arg3', PRO+['lwz r9, #(r3)','lwz r5, #(r9)','bl SYM']+EPI)
def _(fn,c):
    _,_,o1,o2,g,_,_=c
    return HDR+ext(f'void {g}(char*, int, int);\n')+f'extern "C" void {fn}(char* a, int b) {{ {g}(a, b, F(int, F(char*, a, {o1:#x}), {o2:#x})); }}\n'

@fam('call_fieldaddr_const', PRO+['lwz r3, #(r3)','li r4, #','addi r3, r3, #','bl SYM']+EPI)
def _(fn,c):
    _,_,o1,n,o2,g,_,_=c
    return HDR+ext(f'void {g}(char*, int);\n')+f'extern "C" void {fn}(char* a) {{ {g}(F(char*, a, {o1:#x}) + {o2:#x}, {n}); }}\n'

@fam('two_calls', PRO+['bl SYM','bl SYM']+EPI)
def _(fn,c):
    _,_,g,h,_,_=c
    return ext(f'void {g}(void);\n',f'void {h}(void);\n')+f'extern "C" void {fn}(void) {{ {g}(); {h}(); }}\n'

@fam('call_const3_then', PRO+['li r5, #','bl SYM','bl SYM']+EPI)
def _(fn,c):
    _,_,n,g,h,_,_=c
    return ext(f'void {g}(void*, int, int);\n',f'void {h}(void);\n')+f'extern "C" void {fn}(void* a, int b) {{ {g}(a, b, {n}); {h}(); }}\n'

@fam('call_then_fieldcall', PRO2+['mr r30, r3','bl SYM','lwz r3, #(r30)','bl SYM']+EPI2)
def _(fn,c):
    _,_,_,g,o,h,_,_,_=c
    return HDR+ext(f'void {g}(char*);\n',f'void {h}(int);\n')+f'extern "C" void {fn}(char* a) {{ {g}(a); {h}(F(int, a, {o:#x})); }}\n'

PMF_BODY=['lha r8, #(r3)','cmpwi r8, #','blt LBL','lwz r10, #(r3)','slwi r9, r8, #','lha r11, #(r3)','mr r7, r10','lwzx r0, r10, r11','add r9, r9, r0','lwz r10, #(r9)','lwz r9, #(r9)','mr r11, r10','b LBL','LABEL','lwz r11, #(r3)','lwz r7, #(r3)','LABEL','lha r3, #(r3)','cmpwi r8, #','blt LBL','srawi r0, r9, #','add r0, r0, r3','b LBL','LABEL','mr r0, r3','LABEL','add r3, r7, r0','mtlr r11','blrl']
PMF_DECL='struct T { virtual void v(); };\ntypedef void (T::*PMF)();\n'
@fam('pmf_call', PRO+PMF_BODY+EPI)
def _(fn,c):
    idx2,obj,dl2,pfn,obj2,pmf=c[2],c[4],c[6],c[9],c[10],c[11]
    if idx2!=pmf+2 or dl2!=pmf+4 or pfn!=pmf+4 or obj2!=obj: return None
    return HDR+PMF_DECL+f'extern "C" void {fn}(char* f) {{ (F(T*, f, {obj:#x})->*F(PMF, f, {pmf:#x}))(); }}\n'

@fam('vcall_elem', PRO+['mulli r4, r4, #','add r9, r4, r3','lwz r11, #(r9)','addi r4, r4, #','add r3, r3, r4','lha r0, #(r11)','lwz r9, #(r11)','add r3, r3, r0','mtlr r9','blrl']+EPI)
def _(fn,c):
    stride,vp,base,d,d2=c[2],c[3],c[4],c[5],c[6]
    if d2!=d+4 or d%8: return None
    k=d//8-1; vpo=vp-base
    if vpo<0 or stride<vpo+4: return None
    pad=f'    char pad[{vpo:#x}];\n' if vpo else ''
    virt=''.join(f'    virtual void v{i}();\n' for i in range(k+1))
    rest=stride-vpo-4
    w=f'struct W : V {{ char rest[{rest:#x}]; }};\n' if rest else 'struct W : V { };\n'
    bp=f'char pad[{base:#x}]; ' if base else ''
    return f'struct V {{\n{pad}{virt}}};\n{w}struct P {{ {bp}W arr[4]; }};\nextern "C" void {fn}(P* p, int i) {{ p->arr[i].v{k}(); }}\n'

@fam('empty', ['blr'])
def _(fn,c):
    return f'extern "C" void {fn}(void) {{}}\n'

@fam('ret_const', ['li r3, #','blr'])
def _(fn,c):
    (v,)=c
    return f'extern "C" int {fn}(void) {{ return {v}; }}\n'

@fam('ret_sda_addr', ['li r3, SYM@sda21','blr'])
def _(fn,c):
    (s,)=c
    return '#include "port/types.h"\n'+ext(f'extern S32 {s};\n')+f'extern "C" S32* {fn}(void) {{ return &{s}; }}\n'

@fam('ret_arg2', ['mr r3, r4','blr'])
def _(fn,c):
    return f'extern "C" int {fn}(int a, int b) {{ return b; }}\n'

@fam('ret_member_addr', ['addi r3, r3, #','blr'])
def _(fn,c):
    (off,)=c
    return f'extern "C" char* {fn}(char* p) {{ return p + {off:#x}; }}\n'


if __name__=='__main__':
    name=sys.argv[1]; dry='--dry' in sys.argv
    lines,t=FAM[name]
    run_family(name, lines, t, dry=dry)

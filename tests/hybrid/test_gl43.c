/* test_gl43.c - cierre de GL 4.3: glGetInternalformativ/i64v (query2), glObjectPtrLabel,
 * glGetProgramResourceLocationIndex y presencia de toda la superficie 4.3 en la tabla de dispatch. */
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "ctx.h"
#include "gl31.h"
static int fails = 0;
#define CHECK(c,m) do{ if(!(c)){printf("  FAIL: %s\n",m);fails++;} else printf("  ok: %s\n",m);}while(0)
#define Q(t,f,p,v) do{ (v)=-1; gl31_glGetInternalformativ(t,f,p,1,&(v)); }while(0)
extern void* gl31_get_proc_address(const char*);

int main(void){
  if(!ctx_make()) return 1;
  if(gl31_init(ctx_loader)!=0){printf("gl31_init fail\n");return 1;}
  printf("== superficie GL 4.3 en la tabla\n");
  { static const char* fn[] = {
      "glClearBufferData","glClearBufferSubData","glDispatchCompute","glDispatchComputeIndirect","glCopyImageSubData",
      "glDebugMessageControl","glDebugMessageInsert","glDebugMessageCallback","glGetDebugMessageLog","glPushDebugGroup",
      "glPopDebugGroup","glObjectLabel","glGetObjectLabel","glObjectPtrLabel","glGetObjectPtrLabel",
      "glFramebufferParameteri","glGetFramebufferParameteriv","glGetInternalformati64v","glInvalidateTexSubImage",
      "glInvalidateTexImage","glInvalidateBufferSubData","glInvalidateBufferData","glInvalidateFramebuffer",
      "glInvalidateSubFramebuffer","glMultiDrawArraysIndirect","glMultiDrawElementsIndirect","glGetProgramInterfaceiv",
      "glGetProgramResourceIndex","glGetProgramResourceName","glGetProgramResourceiv","glGetProgramResourceLocation",
      "glGetProgramResourceLocationIndex","glShaderStorageBlockBinding","glTexBufferRange","glTexStorage2DMultisample",
      "glTexStorage3DMultisample","glTextureView","glBindVertexBuffer","glVertexAttribFormat","glVertexAttribIFormat",
      "glVertexAttribLFormat","glVertexAttribBinding","glVertexBindingDivisor", NULL };
    int i, miss = 0;
    for(i=0;fn[i];i++) if(!gl31_get_proc_address(fn[i])){ printf("  falta %s\n",fn[i]); miss++; }
    CHECK(miss==0,"las 43 funciones de GL 4.3 estan en la tabla"); }
  printf("== glGetInternalformativ (query2)\n");
  { GLint v; GLint64 v64 = -1;
    Q(GL_TEXTURE_2D,GL_RGBA8,GL_INTERNALFORMAT_SUPPORTED,v); CHECK(v==GL_TRUE,"RGBA8 soportado en 2D");
    Q(GL_TEXTURE_2D,GL_RGBA8,GL_INTERNALFORMAT_RED_SIZE,v);  CHECK(v==8,"RGBA8 RED_SIZE=8");
    Q(GL_TEXTURE_2D,GL_RGB10_A2,GL_INTERNALFORMAT_ALPHA_SIZE,v); CHECK(v==2,"RGB10_A2 ALPHA_SIZE=2");
    Q(GL_TEXTURE_2D,GL_RGB9_E5,GL_INTERNALFORMAT_SHARED_SIZE,v); CHECK(v==5,"RGB9_E5 SHARED_SIZE=5");
    Q(GL_TEXTURE_2D,GL_RGBA8,GL_INTERNALFORMAT_DEPTH_TYPE,v); CHECK(v==GL_NONE,"RGBA8 DEPTH_TYPE=NONE");
    Q(GL_TEXTURE_2D,GL_RGBA32F,GL_INTERNALFORMAT_RED_TYPE,v); CHECK(v==GL_FLOAT,"RGBA32F RED_TYPE=FLOAT");
    Q(GL_TEXTURE_2D,GL_RGBA8UI,GL_INTERNALFORMAT_RED_TYPE,v); CHECK(v==GL_UNSIGNED_INT,"RGBA8UI RED_TYPE=UNSIGNED_INT");
    Q(GL_TEXTURE_2D,GL_DEPTH24_STENCIL8,GL_STENCIL_RENDERABLE,v); CHECK(v==GL_TRUE,"D24S8 STENCIL_RENDERABLE");
    Q(GL_TEXTURE_2D,GL_RGBA8,GL_COLOR_RENDERABLE,v); CHECK(v==GL_TRUE,"RGBA8 COLOR_RENDERABLE");
    Q(GL_TEXTURE_2D,GL_RGB8_SNORM,GL_COLOR_RENDERABLE,v); CHECK(v==GL_FALSE,"RGB8_SNORM no renderizable");
    Q(GL_TEXTURE_2D,GL_RGBA8,GL_FRAMEBUFFER_RENDERABLE,v); CHECK(v==GL_FULL_SUPPORT,"RGBA8 FRAMEBUFFER_RENDERABLE=FULL");
    Q(GL_TEXTURE_2D,GL_SRGB8_ALPHA8,GL_COLOR_ENCODING,v); CHECK(v==GL_SRGB,"SRGB8_ALPHA8 COLOR_ENCODING=SRGB");
    Q(GL_TEXTURE_2D,GL_RGBA8,GL_COLOR_ENCODING,v); CHECK(v==GL_LINEAR,"RGBA8 COLOR_ENCODING=LINEAR");
    Q(GL_TEXTURE_2D,GL_DEPTH_COMPONENT24,GL_TEXTURE_SHADOW,v); CHECK(v==GL_FULL_SUPPORT,"D24 TEXTURE_SHADOW");
    Q(GL_TEXTURE_2D,GL_RGBA8,GL_TEXTURE_SHADOW,v); CHECK(v==GL_NONE,"RGBA8 sin TEXTURE_SHADOW");
    Q(GL_TEXTURE_2D,GL_RGBA8,GL_SHADER_IMAGE_LOAD,v); CHECK(v==(gl31_caps.es31?GL_FULL_SUPPORT:GL_NONE),"RGBA8 SHADER_IMAGE_LOAD segun ES 3.1");
    Q(GL_TEXTURE_2D,GL_R32UI,GL_SHADER_IMAGE_ATOMIC,v); CHECK(v==(gl31_caps.es31?GL_FULL_SUPPORT:GL_NONE),"R32UI SHADER_IMAGE_ATOMIC");
    Q(GL_TEXTURE_2D,GL_RGBA8,GL_SHADER_IMAGE_ATOMIC,v); CHECK(v==GL_NONE,"RGBA8 sin SHADER_IMAGE_ATOMIC");
    Q(GL_TEXTURE_2D,GL_RGBA16F,GL_IMAGE_TEXEL_SIZE,v); CHECK(!gl31_caps.es31||v==64,"RGBA16F IMAGE_TEXEL_SIZE=64");
    Q(GL_TEXTURE_2D,GL_RGBA8,GL_IMAGE_COMPATIBILITY_CLASS,v); CHECK(!gl31_caps.es31||v==GL_IMAGE_CLASS_4_X_8,"RGBA8 clase 4x8");
    Q(GL_TEXTURE_2D,GL_RGBA8,GL_TEXTURE_COMPRESSED,v); CHECK(v==GL_FALSE,"RGBA8 no comprimido");
    Q(GL_TEXTURE_2D,GL_RGBA8,GL_READ_PIXELS_FORMAT,v); CHECK(v==GL_RGBA,"RGBA8 READ_PIXELS_FORMAT=RGBA");
    Q(GL_TEXTURE_2D,GL_RGBA8,GL_READ_PIXELS_TYPE,v); CHECK(v==GL_UNSIGNED_BYTE,"RGBA8 READ_PIXELS_TYPE=UNSIGNED_BYTE");
    Q(GL_TEXTURE_2D,GL_RGBA8I,GL_READ_PIXELS_FORMAT,v); CHECK(v==GL_RGBA_INTEGER,"RGBA8I -> RGBA_INTEGER");
    Q(GL_TEXTURE_2D,GL_RGBA8,GL_VIEW_COMPATIBILITY_CLASS,v); CHECK(v==(gl31_caps.texture_view?GL_VIEW_CLASS_32_BITS:GL_NONE),"RGBA8 clase de vista 32 bits");
    Q(GL_TEXTURE_BUFFER,GL_RGBA8,GL_INTERNALFORMAT_SUPPORTED,v); CHECK(v==GL_TRUE,"RGBA8 valido en TEXTURE_BUFFER");
    Q(GL_TEXTURE_BUFFER,GL_DEPTH_COMPONENT24,GL_INTERNALFORMAT_SUPPORTED,v); CHECK(v==GL_FALSE,"D24 no valido en TEXTURE_BUFFER");
    Q(GL_RENDERBUFFER,GL_RGB9_E5,GL_INTERNALFORMAT_SUPPORTED,v); CHECK(v==GL_FALSE,"RGB9_E5 no valido en renderbuffer");
    Q(GL_TEXTURE_2D,GL_RGBA8,GL_MAX_WIDTH,v); CHECK(v>=2048,"MAX_WIDTH >= 2048");
    Q(GL_TEXTURE_3D,GL_RGBA8,GL_MAX_DEPTH,v); CHECK(v>=256,"MAX_DEPTH 3D >= 256");
    Q(GL_TEXTURE_2D,GL_RGBA8,GL_MAX_DEPTH,v); CHECK(v==0,"MAX_DEPTH en 2D = 0");
    Q(GL_TEXTURE_2D_ARRAY,GL_RGBA8,GL_MAX_LAYERS,v); CHECK(v>=256,"MAX_LAYERS array >= 256");
    gl31_glGetInternalformati64v(GL_TEXTURE_2D,GL_RGBA8,GL_MAX_COMBINED_DIMENSIONS,1,&v64);
    CHECK(v64>=2048LL*2048LL,"i64v MAX_COMBINED_DIMENSIONS >= 2048^2");
    gl31_glGetInternalformati64v(GL_TEXTURE_2D,GL_RGBA8,GL_INTERNALFORMAT_RED_SIZE,1,&v64); CHECK(v64==8,"i64v reenvia propiedades de 32 bit");
    (void)gl31_glGetError();
    gl31_glGetInternalformativ(GL_TEXTURE_2D,GL_RGBA8,0x1234,1,&v); CHECK(gl31_glGetError()==GL_INVALID_ENUM,"pname invalido -> INVALID_ENUM");
    gl31_glGetInternalformativ(GL_TEXTURE_CUBE_MAP_POSITIVE_X,GL_RGBA8,GL_INTERNALFORMAT_SUPPORTED,1,&v); CHECK(gl31_glGetError()==GL_INVALID_ENUM,"target invalido -> INVALID_ENUM");
    gl31_glGetInternalformativ(GL_TEXTURE_2D,GL_RGBA8,GL_INTERNALFORMAT_SUPPORTED,-1,&v); CHECK(gl31_glGetError()==GL_INVALID_VALUE,"bufSize<0 -> INVALID_VALUE");
    { GLint s[16]; memset(s,0,sizeof s); gl31_glGetInternalformativ(GL_RENDERBUFFER,GL_RGBA8,GL_SAMPLES,16,s);
      CHECK(gl31_glGetError()==0 && s[0]>=4,"RENDERBUFFER SAMPLES lo da el backend"); }
    Q(GL_TEXTURE_2D,GL_RGBA8,GL_NUM_SAMPLE_COUNTS,v); CHECK(v==0,"TEXTURE_2D sin multisample: NUM_SAMPLE_COUNTS=0"); }
  printf("== glObjectPtrLabel\n");
  { GLsync s = gl31_glFenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE,0); char b[32]; GLsizei l=-1;
    gl31_glObjectPtrLabel(s,-1,"mi sync"); CHECK(gl31_glGetError()==0,"ObjectPtrLabel sin error");
    gl31_glGetObjectPtrLabel(s,sizeof b,&l,b); CHECK(l==7&&strcmp(b,"mi sync")==0,"GetObjectPtrLabel devuelve la etiqueta");
    gl31_glGetObjectPtrLabel(s,4,&l,b); CHECK(l==3&&strcmp(b,"mi ")==0,"bufSize recorta y termina en NUL");
    gl31_glObjectPtrLabel(s,0,NULL); gl31_glGetObjectPtrLabel(s,sizeof b,&l,b); CHECK(l==0&&b[0]==0,"label NULL borra la etiqueta");
    gl31_glObjectPtrLabel((void*)0x1234,-1,"x"); CHECK(gl31_glGetError()==GL_INVALID_VALUE,"puntero que no es sync -> INVALID_VALUE");
    gl31_glGetObjectPtrLabel(s,-1,&l,b); CHECK(gl31_glGetError()==GL_INVALID_VALUE,"bufSize<0 -> INVALID_VALUE");
    gl31_glDeleteSync(s); }
  printf("== glGetProgramResourceLocationIndex\n");
  { const char* vs="#version 430 core\nlayout(location=0) in vec4 p; void main(){gl_Position=p;}";
    const char* fs="#version 430 core\nlayout(location=0) out vec4 c; void main(){c=vec4(1);}";
    GLuint v=gl31_glCreateShader(GL_VERTEX_SHADER), f=gl31_glCreateShader(GL_FRAGMENT_SHADER), p=gl31_glCreateProgram(); GLint ok=0, r;
    gl31_glShaderSource(v,1,&vs,NULL); gl31_glCompileShader(v); gl31_glShaderSource(f,1,&fs,NULL); gl31_glCompileShader(f);
    gl31_glAttachShader(p,v); gl31_glAttachShader(p,f); gl31_glLinkProgram(p); gl31_glGetProgramiv(p,GL_LINK_STATUS,&ok);
    CHECK(ok,"programa 4.30 enlaza");
    if(ok){ (void)gl31_glGetError();
      r=gl31_glGetProgramResourceLocationIndex(p,GL_PROGRAM_OUTPUT,"c"); CHECK(r==0&&gl31_glGetError()==0,"salida 'c' -> indice 0");
      r=gl31_glGetProgramResourceLocationIndex(p,GL_PROGRAM_OUTPUT,"nope"); CHECK(r==-1,"salida inexistente -> -1");
      (void)gl31_glGetError(); r=gl31_glGetProgramResourceLocationIndex(p,GL_UNIFORM,"c");
      CHECK(r==-1&&gl31_glGetError()==GL_INVALID_ENUM,"interfaz != PROGRAM_OUTPUT -> INVALID_ENUM"); } }
  printf("%s (%d fallos)\n", fails?"FALLO":"OK", fails);
  return fails?1:0;
}

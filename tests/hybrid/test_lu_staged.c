/* test_lu_staged.c - glClipControl y GL_DEPTH_CLAMP en programas con tessellation y/o geometry.
 * La correccion de gl_Position debe aplicarse en la ULTIMA etapa de vertices (GS > TES > VS) y
 * exactamente una vez. Tres configuraciones: solo GS, solo TES (con TCS), y TCS+TES+GS. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "ctx.h"
#include "gl31.h"
static int fails = 0;
#define CHECK(c, m) do { if (!(c)) { printf("  FAIL: %s\n", m); fails++; } else printf("  ok: %s\n", m); } while (0)
#define W 64
static unsigned char px[W * W * 4];
static void clear(void) { gl31_glClearColor(0, 0, 0, 0); gl31_glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); }
static void rd(void) { gl31_glReadPixels(0, 0, W, W, GL_RGBA, GL_UNSIGNED_BYTE, px); }
static int lit(void) { int n = 0; for (int i = 0; i < W * W; i++) if (px[i * 4] || px[i * 4 + 1] || px[i * 4 + 2]) n++; return n; }
static unsigned char* P(int x, int y) { return &px[(y * W + x) * 4]; }

/* VS: posicion del arreglo, con z del uniforme-constante (se pasa por macro) */
#define VS_SRC(ZSTR) "#version 400 core\nconst vec2 P[3]=vec2[3](vec2(-1.0,-1.0),vec2(3.0,-1.0),vec2(-1.0,3.0));\n" \
                     "void main(){gl_Position=vec4(P[gl_VertexID]," ZSTR ",1.0);}"
#define VS_Y_SRC "#version 400 core\nconst vec2 Q[3]=vec2[3](vec2(-1.0,0.0),vec2(1.0,0.0),vec2(0.0,1.0));\n" \
                 "void main(){gl_Position=vec4(Q[gl_VertexID],0.0,1.0);}"
static const char* TCS_SRC =
    "#version 400 core\nlayout(vertices=3) out;\n"
    "void main(){gl_out[gl_InvocationID].gl_Position=gl_in[gl_InvocationID].gl_Position;\n"
    "if(gl_InvocationID==0){gl_TessLevelOuter[0]=1.0;gl_TessLevelOuter[1]=1.0;gl_TessLevelOuter[2]=1.0;gl_TessLevelInner[0]=1.0;}}";
static const char* TES_SRC =
    "#version 400 core\nlayout(triangles,equal_spacing,ccw) in;\n"
    "void main(){gl_Position=gl_TessCoord.x*gl_in[0].gl_Position+gl_TessCoord.y*gl_in[1].gl_Position+gl_TessCoord.z*gl_in[2].gl_Position;}";
static const char* GS_SRC =
    "#version 400 core\nlayout(triangles) in;layout(triangle_strip,max_vertices=3) out;\n"
    "void main(){for(int i=0;i<3;i++){gl_Position=gl_in[i].gl_Position;EmitVertex();}EndPrimitive();}";
static const char* FS_RED = "#version 330 core\nout vec4 c;void main(){c=vec4(1,0,0,1);}";
static const char* FS_Z   = "#version 330 core\nout vec4 c;void main(){c=vec4(gl_FragCoord.z,0.0,0.0,1.0);}";

static GLuint compile(GLenum t, const char* src)
{
    GLuint s = gl31_glCreateShader(t); GLint ok = 0; char log[1024];
    gl31_glShaderSource(s, 1, &src, NULL); gl31_glCompileShader(s);
    gl31_glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) { gl31_glGetShaderInfoLog(s, 1024, NULL, log); printf("  shader 0x%x: %s\n", t, log); return 0; }
    return s;
}
/* cfg: bit0 = TCS+TES, bit1 = GS */
static GLuint prog_make(int cfg, const char* vs, const char* fs)
{
    GLuint p = gl31_glCreateProgram(), s; GLint ok = 0; char log[1024];
    if (!(s = compile(GL_VERTEX_SHADER, vs))) return 0;   gl31_glAttachShader(p, s);
    if (cfg & 1) {
        if (!(s = compile(GL_TESS_CONTROL_SHADER, TCS_SRC))) return 0;    gl31_glAttachShader(p, s);
        if (!(s = compile(GL_TESS_EVALUATION_SHADER, TES_SRC))) return 0; gl31_glAttachShader(p, s);
    }
    if (cfg & 2) { if (!(s = compile(GL_GEOMETRY_SHADER, GS_SRC))) return 0; gl31_glAttachShader(p, s); }
    if (!(s = compile(GL_FRAGMENT_SHADER, fs))) return 0; gl31_glAttachShader(p, s);
    gl31_glLinkProgram(p);
    gl31_glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok) { gl31_glGetProgramInfoLog(p, 1024, NULL, log); printf("  LINK: %s\n", log); return 0; }
    return p;
}
static void draw(int cfg)
{
    if (cfg & 1) { gl31_glPatchParameteri(GL_PATCH_VERTICES, 3); gl31_glDrawArrays(GL_PATCHES, 0, 3); }
    else gl31_glDrawArrays(GL_TRIANGLES, 0, 3);
}

static void run_cfg(int cfg, const char* name)
{
    char m[160];
    printf("-- %s\n", name);
    /* ---- profundidad: z clip = 0.25 ---- */
    GLuint pz = prog_make(cfg, VS_SRC("0.25"), FS_Z);
    snprintf(m, sizeof m, "[%s] programa enlaza (z)", name); CHECK(pz != 0, m); if (!pz) return;
    snprintf(m, sizeof m, "[%s] gl31_program_staged", name); CHECK(gl31_program_staged(pz) == 1, m);
    gl31_glUseProgram(pz); gl31_glClipControl(GL_LOWER_LEFT, GL_NEGATIVE_ONE_TO_ONE);
    clear(); draw(cfg); rd(); int r0 = P(32, 32)[0];
    gl31_glClipControl(GL_LOWER_LEFT, GL_ZERO_TO_ONE);
    clear(); draw(cfg); rd(); int r1 = P(32, 32)[0];
    printf("  depth N1_TO_1=%d (esperado ~159)  ZERO_TO_ONE=%d (esperado ~64)\n", r0, r1);
    snprintf(m, sizeof m, "[%s] depth por defecto = 0.625", name);           CHECK(r0 >= 156 && r0 <= 162, m);
    snprintf(m, sizeof m, "[%s] ZERO_TO_ONE: depth = 0.25 exacto (una vez)", name); CHECK(r1 >= 61 && r1 <= 67, m);
    gl31_glClipControl(GL_LOWER_LEFT, GL_NEGATIVE_ONE_TO_ONE);
    /* ---- flip de Y: triangulo en la mitad superior del clip space ---- */
    GLuint py = prog_make(cfg, VS_Y_SRC, FS_RED); if (!py) { fails++; return; }
    gl31_glUseProgram(py); gl31_glDisable(GL_CULL_FACE);
    clear(); draw(cfg); rd(); int up_ok = P(32, 48)[0] == 255 && P(32, 16)[0] == 0;
    gl31_glClipControl(GL_UPPER_LEFT, GL_NEGATIVE_ONE_TO_ONE);
    clear(); draw(cfg); rd(); int dn_ok = P(32, 16)[0] == 255 && P(32, 48)[0] == 0;
    snprintf(m, sizeof m, "[%s] LOWER_LEFT: triangulo arriba", name);            CHECK(up_ok, m);
    snprintf(m, sizeof m, "[%s] UPPER_LEFT: triangulo invertido en Y", name);    CHECK(dn_ok, m);
    /* el flip de Y y el sentido de las caras deben ir juntos: la cara frontal sigue visible */
    gl31_glFrontFace(GL_CCW); gl31_glEnable(GL_CULL_FACE); gl31_glCullFace(GL_BACK);
    clear(); draw(cfg); rd();
    snprintf(m, sizeof m, "[%s] UPPER_LEFT: la cara frontal no se descarta", name); CHECK(lit() > 0, m);
    gl31_glDisable(GL_CULL_FACE); gl31_glClipControl(GL_LOWER_LEFT, GL_NEGATIVE_ONE_TO_ONE);
    /* ---- depth clamp: z > far ---- */
    GLuint pd = prog_make(cfg, VS_SRC("1.5"), FS_RED); if (!pd) { fails++; return; }
    gl31_glUseProgram(pd);
    clear(); draw(cfg); rd(); snprintf(m, sizeof m, "[%s] z > far sin depth clamp: recortado", name); CHECK(lit() == 0, m);
    gl31_glEnable(GL_DEPTH_CLAMP);
    clear(); draw(cfg); rd(); snprintf(m, sizeof m, "[%s] GL_DEPTH_CLAMP: se dibuja", name); CHECK(lit() == W * W, m);
    gl31_glDisable(GL_DEPTH_CLAMP);
    /* ---- los uniforms propios no se ven desde la app ---- */
    { GLint na = -1; gl31_glGetProgramiv(pz, GL_ACTIVE_UNIFORMS, &na);
      snprintf(m, sizeof m, "[%s] 0 uniforms activos visibles (sin lorica_*)", name); CHECK(na == 0, m); }
    snprintf(m, sizeof m, "[%s] sin error GL pendiente", name); CHECK(gl31_glGetError() == GL_NO_ERROR, m);
}

int main(void)
{
    if (!ctx_make()) return 1;
    if (gl31_init(ctx_loader) != 0) { printf("gl31_init fail\n"); return 1; }
    printf("backend: geometry=%d tess=%d\n", gl31_caps.geometry, gl31_caps.tess);
    GLuint tex, fbo, rb, vao;
    gl31_glGenTextures(1, &tex); gl31_glBindTexture(GL_TEXTURE_2D, tex); gl31_glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA8, W, W);
    gl31_glGenRenderbuffers(1, &rb); gl31_glBindRenderbuffer(GL_RENDERBUFFER, rb); gl31_glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, W, W);
    gl31_glGenFramebuffers(1, &fbo); gl31_glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    gl31_glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex, 0);
    gl31_glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, rb);
    CHECK(gl31_glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE, "FBO completo");
    gl31_glGenVertexArrays(1, &vao); gl31_glBindVertexArray(vao); gl31_glViewport(0, 0, W, W);
    if (gl31_caps.geometry) run_cfg(2, "VS+GS");  else printf("-- VS+GS: omitido (sin geometry shader)\n");
    if (gl31_caps.tess)     run_cfg(1, "VS+TCS+TES"); else printf("-- VS+TCS+TES: omitido (sin tessellation)\n");
    if (gl31_caps.geometry && gl31_caps.tess) run_cfg(3, "VS+TCS+TES+GS");
    gl31_shutdown();
    printf(fails ? "RESULT: %d FALLOS\n" : "RESULT: TODO OK\n", fails);
    return fails != 0;
}

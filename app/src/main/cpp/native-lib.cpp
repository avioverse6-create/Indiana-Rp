#include <jni.h>
#include <GLES3/gl3.h>
#include <android/log.h>
#include <cmath>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <time.h>
#include <strings.h>
#include <android/asset_manager_jni.h>
#include "rw_dff_loader.h"
#include "ifp_reader.h"

#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR,"IndianaRp",__VA_ARGS__)
static constexpr float PI=3.14159265359f;
static GLuint gProgram=0,gVao=0,gVbo=0,gHudVbo=0;
static GLint gMvp=-1,gColor=-1;
static int gWidth=1,gHeight=1;
static float playerX=0,playerZ=0,playerYaw=0,playerY=0,verticalSpeed=0;
static float moveX=0,moveY=0,cameraDrag=0,walkClock=0,punchClock=0;
static bool isGrounded=true,isRunning=false,jumpQueued=false,punchQueued=false;
enum class MotionState { Idle, Walk, Run, Jump, Land, Punch };
static MotionState motionState=MotionState::Idle;
static float landClock=0;
static float moneyValue=1250.0f;
static std::unordered_map<int,int> pointerRoles;
static std::unordered_map<int,float> pointerLastX;
static double previousTime=0;
struct GpuGeometry { GLuint vao=0,vbo=0,ebo=0; GLsizei indexCount=0; };
static std::vector<GpuGeometry> gModelMeshes;
static anim::Package gPedAnimations;
static const anim::Clip* gIdleClip=nullptr; static const anim::Clip* gWalkClip=nullptr; static const anim::Clip* gRunClip=nullptr; static const anim::Clip* gJumpClip=nullptr; static const anim::Clip* gPunchClip=nullptr;
static anim::Player gAnimationPlayer;

struct Mat4 { float v[16]; };
struct Vec3 { float x,y,z; };
static double nowSeconds(){ timespec t{}; clock_gettime(CLOCK_MONOTONIC,&t); return t.tv_sec+t.tv_nsec/1e9; }
static Mat4 identity(){ Mat4 m{};m.v[0]=m.v[5]=m.v[10]=m.v[15]=1;return m; }
static Mat4 multiply(const Mat4&a,const Mat4&b){Mat4 o{};for(int c=0;c<4;c++)for(int r=0;r<4;r++)for(int k=0;k<4;k++)o.v[c*4+r]+=a.v[k*4+r]*b.v[c*4+k];return o;}
static Mat4 perspective(float fov,float aspect,float n,float f){Mat4 m{};float q=1/tanf(fov*.5f);m.v[0]=q/aspect;m.v[5]=q;m.v[10]=(f+n)/(n-f);m.v[11]=-1;m.v[14]=(2*f*n)/(n-f);return m;}
static Mat4 lookAt(Vec3 eye,Vec3 target){Vec3 f{target.x-eye.x,target.y-eye.y,target.z-eye.z};float l=sqrtf(f.x*f.x+f.y*f.y+f.z*f.z);f={f.x/l,f.y/l,f.z/l};Vec3 s{f.z,0,-f.x};l=sqrtf(s.x*s.x+s.z*s.z);s={s.x/l,0,s.z/l};Vec3 u{s.y*f.z-s.z*f.y,s.z*f.x-s.x*f.z,s.x*f.y-s.y*f.x};Mat4 m=identity();m.v[0]=s.x;m.v[4]=s.y;m.v[8]=s.z;m.v[1]=u.x;m.v[5]=u.y;m.v[9]=u.z;m.v[2]=-f.x;m.v[6]=-f.y;m.v[10]=-f.z;m.v[12]=-(s.x*eye.x+s.y*eye.y+s.z*eye.z);m.v[13]=-(u.x*eye.x+u.y*eye.y+u.z*eye.z);m.v[14]=f.x*eye.x+f.y*eye.y+f.z*eye.z;return m;}
static Mat4 transform(float x,float y,float z,float sx,float sy,float sz,float yaw=0){Mat4 m=identity();float c=cosf(yaw),s=sinf(yaw);m.v[0]=c*sx;m.v[2]=-s*sx;m.v[5]=sy;m.v[8]=s*sz;m.v[10]=c*sz;m.v[12]=x;m.v[13]=y;m.v[14]=z;return m;}
static GLuint compileShader(GLenum type,const char*source){GLuint s=glCreateShader(type);glShaderSource(s,1,&source,nullptr);glCompileShader(s);GLint ok=0;glGetShaderiv(s,GL_COMPILE_STATUS,&ok);if(!ok){char log[1024];glGetShaderInfoLog(s,sizeof(log),nullptr,log);LOGE("Shader compile failed: %s",log);}return s;}
static void createPipeline(){
 const char*vs="#version 300 es\nlayout(location=0) in vec3 position;uniform mat4 uMvp;void main(){gl_Position=uMvp*vec4(position,1.0);}";
 const char*fs="#version 300 es\nprecision mediump float;uniform vec4 uColor;out vec4 fragColor;void main(){fragColor=uColor;}";
 GLuint v=compileShader(GL_VERTEX_SHADER,vs),f=compileShader(GL_FRAGMENT_SHADER,fs);gProgram=glCreateProgram();glAttachShader(gProgram,v);glAttachShader(gProgram,f);glLinkProgram(gProgram);glDeleteShader(v);glDeleteShader(f);
 GLint linked=0;glGetProgramiv(gProgram,GL_LINK_STATUS,&linked);if(!linked)LOGE("Program link failed");
 gMvp=glGetUniformLocation(gProgram,"uMvp");gColor=glGetUniformLocation(gProgram,"uColor");
 const float cube[]={
 -.5f,-.5f,-.5f, .5f,-.5f,-.5f, .5f,.5f,-.5f, -.5f,-.5f,-.5f, .5f,.5f,-.5f, -.5f,.5f,-.5f,
 -.5f,-.5f,.5f, .5f,.5f,.5f, .5f,-.5f,.5f, -.5f,-.5f,.5f, -.5f,.5f,.5f, .5f,.5f,.5f,
 -.5f,-.5f,-.5f, -.5f,.5f,.5f, -.5f,-.5f,.5f, -.5f,-.5f,-.5f, -.5f,.5f,-.5f, -.5f,.5f,.5f,
 .5f,-.5f,-.5f, .5f,-.5f,.5f, .5f,.5f,.5f, .5f,-.5f,-.5f, .5f,.5f,.5f, .5f,.5f,-.5f,
 -.5f,-.5f,-.5f, .5f,-.5f,.5f, .5f,-.5f,-.5f, -.5f,-.5f,-.5f, -.5f,-.5f,.5f, .5f,-.5f,.5f,
 -.5f,.5f,-.5f, .5f,.5f,-.5f, .5f,.5f,.5f, -.5f,.5f,-.5f, .5f,.5f,.5f, -.5f,.5f,.5f};
 glGenVertexArrays(1,&gVao);glBindVertexArray(gVao);glGenBuffers(1,&gVbo);glBindBuffer(GL_ARRAY_BUFFER,gVbo);glBufferData(GL_ARRAY_BUFFER,sizeof(cube),cube,GL_STATIC_DRAW);glEnableVertexAttribArray(0);glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,3*sizeof(float),nullptr);
 glGenBuffers(1,&gHudVbo);glBindBuffer(GL_ARRAY_BUFFER,gHudVbo);glBufferData(GL_ARRAY_BUFFER,36*9*sizeof(float),nullptr,GL_DYNAMIC_DRAW);glEnable(GL_DEPTH_TEST);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
}
static void drawCube(const Mat4&vp,float x,float y,float z,float sx,float sy,float sz,float r,float g,float b,float a=1,float yaw=0){Mat4 m=multiply(vp,transform(x,y,z,sx,sy,sz,yaw));glUniformMatrix4fv(gMvp,1,GL_FALSE,m.v);glUniform4f(gColor,r,g,b,a);glDrawArrays(GL_TRIANGLES,0,36);}
static void drawDisc(float x,float y,float radius,float r,float g,float b,float alpha,int segments=36){
 std::vector<float> p;p.reserve(segments*9);for(int i=0;i<segments;i++){float a=i*2*PI/segments,b=(i+1)*2*PI/segments;p.insert(p.end(),{x,y,0,x+cosf(a)*radius,y+sinf(a)*radius,0,x+cosf(b)*radius,y+sinf(b)*radius,0});}
 glBindBuffer(GL_ARRAY_BUFFER,gHudVbo);glBufferSubData(GL_ARRAY_BUFFER,0,p.size()*sizeof(float),p.data());glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,0,nullptr);glEnableVertexAttribArray(0);Mat4 id=identity();glUniformMatrix4fv(gMvp,1,GL_FALSE,id.v);glUniform4f(gColor,r,g,b,alpha);glDrawArrays(GL_TRIANGLES,0,(GLsizei)p.size()/3);
}
static void drawHud(){
 glDisable(GL_DEPTH_TEST);
 // Circular minimap frame; map markers are placeholders until world map tiles are imported.
 drawDisc(-.76f,.76f,.19f,.025f,.03f,.035f,.88f);drawDisc(-.76f,.76f,.17f,.17f,.24f,.18f,1);drawDisc(-.76f,.76f,.151f,.27f,.38f,.26f,1);
 drawDisc(-.76f,.76f,.006f,1,1,1,1,16);drawDisc(-.76f,.76f,.014f,.92f,.12f,.1f,1,16);
 // Top-right money counter panel and value indicator.
 drawDisc(.77f,.82f,.12f,.025f,.025f,.025f,.65f);
 // Mobile controls: joystick left, sprint toggle, punch, jump and interaction/action cluster.
 drawDisc(-.78f,-.69f,.19f,.02f,.025f,.03f,.52f);drawDisc(-.78f,-.69f,.105f,.48f,.51f,.52f,.42f);
 drawDisc(-.78f,-.69f,.052f,.72f,.73f,.74f,.72f);
 drawDisc(-.48f,-.83f,.07f,.06f,.06f,.06f,.65f);
 drawDisc(.78f,-.68f,.105f,.68f,.10f,.08f,.82f); // punch
 drawDisc(.59f,-.44f,.083f,.84f,.72f,.18f,.9f); // jump
 drawDisc(.89f,-.40f,.073f,.84f,.72f,.18f,.9f); // sprint
 drawDisc(.89f,-.15f,.063f,.18f,.55f,.84f,.85f); // secondary action
 glBindBuffer(GL_ARRAY_BUFFER,gVbo);glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,3*sizeof(float),nullptr);
 glEnable(GL_DEPTH_TEST);
}
static void update(float dt){
 float magnitude=sqrtf(moveX*moveX+moveY*moveY);
 if(magnitude>.12f){
  float dx=moveX, dz=moveY, len=sqrtf(dx*dx+dz*dz);if(len>1){dx/=len;dz/=len;}
  float speed=isRunning?6.0f:2.35f;
  playerX+=(dx*cosf(playerYaw)+dz*sinf(playerYaw))*speed*dt;
  playerZ+=(-dx*sinf(playerYaw)+dz*cosf(playerYaw))*speed*dt;
  walkClock+=dt*(isRunning?12.0f:7.0f);
 }
 if(jumpQueued&&isGrounded){verticalSpeed=6.2f;isGrounded=false;}jumpQueued=false;
 bool wasAirborne=!isGrounded;
 if(!isGrounded){verticalSpeed-=15.5f*dt;playerY+=verticalSpeed*dt;if(playerY<=0){playerY=0;verticalSpeed=0;isGrounded=true;}}
 if(wasAirborne&&isGrounded)landClock=.18f;
 if(landClock>0)landClock=std::max(0.0f,landClock-dt);
 if(punchQueued)punchClock=.42f;
 punchQueued=false;
 if(punchClock>0)punchClock=std::max(0.0f,punchClock-dt);
 if(punchClock>0)motionState=MotionState::Punch;
 else if(!isGrounded)motionState=MotionState::Jump;
 else if(landClock>0)motionState=MotionState::Land;
 else if(magnitude>.12f)motionState=isRunning?MotionState::Run:MotionState::Walk;
 else motionState=MotionState::Idle;
 const anim::Clip* desired=nullptr;
 switch(motionState){case MotionState::Walk:desired=gWalkClip;break;case MotionState::Run:desired=gRunClip;break;case MotionState::Jump:desired=gJumpClip;break;case MotionState::Punch:desired=gPunchClip;break;default:desired=gIdleClip;break;}
 if(desired&&desired!=gAnimationPlayer.current)gAnimationPlayer.play(desired,true,.16f);
 gAnimationPlayer.update(dt);
}
static void drawImportedModel(const Mat4& vp){
 for(const auto& mesh:gModelMeshes){ Mat4 m=multiply(vp,transform(playerX,playerY,playerZ,1.0f,1.0f,1.0f,playerYaw)); glUniformMatrix4fv(gMvp,1,GL_FALSE,m.v); glUniform4f(gColor,.72f,.68f,.61f,1.0f); glBindVertexArray(mesh.vao); glDrawElements(GL_TRIANGLES,mesh.indexCount,GL_UNSIGNED_INT,nullptr); }
 glBindVertexArray(gVao);
}
static void render(){
 double t=nowSeconds();float dt=previousTime>0?float(t-previousTime):1.0f/60.0f;previousTime=t;dt=std::clamp(dt,1.0f/240.0f,1.0f/30.0f);update(dt);
 glViewport(0,0,gWidth,gHeight);glClearColor(.47f,.70f,.84f,1);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);glUseProgram(gProgram);glBindVertexArray(gVao);
 float aspect=float(gWidth)/std::max(1,gHeight);Mat4 projection=perspective(55*PI/180,aspect,.1f,1200);
 Vec3 target{playerX,1.0f+playerY,playerZ};Vec3 eye{playerX-sinf(playerYaw)*5.2f,3.05f+playerY,playerZ-cosf(playerYaw)*5.2f};Mat4 vp=multiply(projection,lookAt(eye,target));
 // One continuous collision floor, so there are no gaps between ground tiles.
 drawCube(vp,playerX,-.14f,playerZ,1200,.25f,1200,.28f,.43f,.27f);
 // Sparse orientation grid; geometry stays centered on the player to avoid world-edge holes.
 for(int i=-12;i<=12;i++){drawCube(vp,playerX+i*20,-.006f,playerZ,.025f,.012f,1200,.32f,.47f,.31f);drawCube(vp,playerX,-.005f,playerZ+i*20,1200,.012f,.025f,.32f,.47f,.31f);}
 float movement=sqrtf(moveX*moveX+moveY*moveY);
 float stride=(motionState==MotionState::Walk||motionState==MotionState::Run)?sinf(walkClock)*.43f:0;
 float bob=movement>.12f?fabsf(sinf(walkClock*2))*.035f:0;
 if(motionState==MotionState::Land)bob-=.06f;
 float y=.18f+playerY+bob;
 if(!gModelMeshes.empty()) drawImportedModel(vp);
 else {
  // Temporary mannequin remains only as a fallback when models/player.dff is absent.
  drawCube(vp,playerX,y+.52f,playerZ,.48f,.78f,.27f,.12f,.24f,.68f,1,playerYaw);
  drawCube(vp,playerX,y+1.10f,playerZ,.38f,.38f,.36f,.68f,.45f,.30f,1,playerYaw);
  drawCube(vp,playerX,y+1.36f,playerZ,.28f,.12f,.29f,.07f,.07f,.07f,1,playerYaw);
  drawCube(vp,playerX-.13f,y+.08f+stride*.42f,playerZ,.17f,.52f,.18f,.10f,.11f,.15f,1,playerYaw);
  float punchReach=punchClock>0?-.48f:0;
  drawCube(vp,playerX+.13f+punchReach,y+.52f+stride,playerZ,.16f,.58f,.17f,.12f,.24f,.68f,1,playerYaw);
  drawCube(vp,playerX-.34f,y+.51f-stride,playerZ,.16f,.58f,.17f,.12f,.24f,.68f,1,playerYaw);
  drawCube(vp,playerX+.34f+punchReach,y+.51f+stride,playerZ,.16f,.58f,.17f,.12f,.24f,.68f,1,playerYaw);
 }
 drawHud();
}
extern "C" JNIEXPORT void JNICALL Java_com_indianarp_GameRenderer_nativeInit(JNIEnv* env,jclass,jobject javaAssets){
 createPipeline();previousTime=0;gModelMeshes.clear();gPedAnimations={};gIdleClip=gWalkClip=gRunClip=gJumpClip=gPunchClip=nullptr;gAnimationPlayer={};
 AAssetManager* assets=AAssetManager_fromJava(env,javaAssets);
 if(!assets){LOGE("Android asset manager unavailable");return;}
 AAsset* ifp=AAssetManager_open(assets,"anim/ped.ifp",AASSET_MODE_BUFFER);
 if(ifp){
  off_t ifpLength=AAsset_getLength(ifp);std::vector<uint8_t> ifpBytes((size_t)ifpLength);
  int ifpRead=(int)AAsset_read(ifp,ifpBytes.data(),ifpBytes.size());AAsset_close(ifp);
  if(ifpRead==ifpLength){gPedAnimations=anim::loadAnp3(ifpBytes.data(),ifpBytes.size());if(gPedAnimations.error.empty()){
   auto findClip=[](const char* name)->const anim::Clip*{for(const auto& clip:gPedAnimations.clips)if(strcasecmp(clip.name.c_str(),name)==0)return &clip;return nullptr;};
   gIdleClip=findClip("IDLE_STANCE");gWalkClip=findClip("WALK_player");gRunClip=findClip("RUN_player");gJumpClip=findClip("JUMP_glide");gPunchClip=findClip("FIGHTA_1");
   LOGE("Loaded ped.ifp: %zu clips; walk=%p run=%p",gPedAnimations.clips.size(),(void*)gWalkClip,(void*)gRunClip);
  }else LOGE("IFP parse failed: %s",gPedAnimations.error.c_str());}
 }else LOGE("anim/ped.ifp missing; procedural motion only");
 AAsset* file=AAssetManager_open(assets,"models/player.dff",AASSET_MODE_BUFFER);
 if(!file){LOGE("models/player.dff not packaged; using fallback character");return;}
 off_t length=AAsset_getLength(file);std::vector<uint8_t> bytes((size_t)length);
 int read=(int)AAsset_read(file,bytes.data(),bytes.size());AAsset_close(file);
 if(read!=length){LOGE("Could not read complete player DFF");return;}
 rw::Model model=rw::loadDff(bytes.data(),bytes.size());
 if(!model.ok()){LOGE("DFF load failed: %s",model.error.c_str());return;}
 for(const auto& geometry:model.geometries){
  if(geometry.positions.empty()||geometry.triangles.empty())continue;
  std::vector<uint32_t> indices;indices.reserve(geometry.triangles.size()*3);
  for(const auto& tri:geometry.triangles){indices.push_back(tri.a);indices.push_back(tri.b);indices.push_back(tri.c);}
  GpuGeometry gpu;gpu.indexCount=(GLsizei)indices.size();
  glGenVertexArrays(1,&gpu.vao);glBindVertexArray(gpu.vao);
  glGenBuffers(1,&gpu.vbo);glBindBuffer(GL_ARRAY_BUFFER,gpu.vbo);
  glBufferData(GL_ARRAY_BUFFER,geometry.positions.size()*sizeof(rw::Vec3),geometry.positions.data(),GL_STATIC_DRAW);
  glEnableVertexAttribArray(0);glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,sizeof(rw::Vec3),nullptr);
  glGenBuffers(1,&gpu.ebo);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,gpu.ebo);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER,indices.size()*sizeof(uint32_t),indices.data(),GL_STATIC_DRAW);
  gModelMeshes.push_back(gpu);
 }
 glBindVertexArray(gVao);
 LOGE("Loaded player DFF geometries: %zu",gModelMeshes.size());
}
extern "C" JNIEXPORT void JNICALL Java_com_indianarp_GameRenderer_nativeResize(JNIEnv*,jclass,jint w,jint h){gWidth=std::max(1,(int)w);gHeight=std::max(1,(int)h);}
extern "C" JNIEXPORT void JNICALL Java_com_indianarp_GameRenderer_nativeFrame(JNIEnv*,jclass){render();}
extern "C" JNIEXPORT void JNICALL Java_com_indianarp_MainActivity_nativeTouch(JNIEnv*,jclass,jint id,jfloat x,jfloat y,jint phase){
 if(phase==0){
  if(id<0){pointerRoles.clear();pointerLastX.clear();moveX=moveY=0;isRunning=false;return;}
  auto it=pointerRoles.find(id);if(it!=pointerRoles.end()){if(it->second==1)moveX=moveY=0;pointerRoles.erase(it);}pointerLastX.erase(id);
  isRunning=false;for(const auto &entry:pointerRoles)if(entry.second==2)isRunning=true;return;
 }
 if(phase==1){
  int role=0;
  if(x<.34f&&y>.42f)role=1;
  else if(x>.85f&&y>.62f&&y<.80f)role=2;
  else if(x>.68f&&y>.80f)role=3;
  else if(x>.68f&&y>.62f&&y<.80f)role=4;
  else if(x>.78f&&y<.30f)role=5;
  pointerRoles[id]=role;pointerLastX[id]=x;
  if(role==3)punchQueued=true;
  if(role==4)jumpQueued=true;
  isRunning=false;for(const auto &entry:pointerRoles)if(entry.second==2)isRunning=true;
 }
 auto it=pointerRoles.find(id);if(it==pointerRoles.end())return;
 if(it->second==1){moveX=std::clamp((x-.20f)*5.0f,-1.0f,1.0f);moveY=std::clamp((.72f-y)*4.5f,-1.0f,1.0f);}
 else if(it->second==5){float last=pointerLastX[id];playerYaw+=(x-last)*3.2f;pointerLastX[id]=x;}
}

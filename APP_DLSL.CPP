// currently just for WatcomC11 (and OpenWatcom)
// a somehow failed experiment of a shadertoy in dos
// however it is maybe usable just load test.dsl and
// reduce the divider to 1 and compile and run
// i know this program is not usable, however it somehow
// shows on how to execute directly with watcomc, but
// it doesn't do this very well at all. As said it's just a failed experiment
#include "ARRAY.HPP"
#include "STRING.HPP"
#include "FILEDLG.HPP"
#include "GL.H"
#include "IMGUI.H"
#include "IMGUIGL.HPP"
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include "APP_DKRN.H"

#define MAX_SHADERSOURCE_LENGTH 128000
#define KERNELSTRUCTURE_FILENAME "APP_DKRN.H"
#define OBJ_C_FILENAME "APP_DOBJ.CPP"
#define OBJ_EXE_FILENAME "APP_DOBJ.EXE"
#define OBJ_OBJ_FILENAME "APP_DOBJ.OBJ"
#define OBJ_ERR_FILENAME "APP_DOBJ.TMP"
#define OBJ_ERR2_FILENAME "APP_DOBJ.ERR"

#define OPC_RET_NEAR 0xC3
#define OPC_RET_FAR 0xCB
#define OPC_CALL 0xE8

DLSL_BAG bag;
FileDialog fileDialog;

Array<unsigned char> shaderCodeArray;
unsigned int marker1 = 0;
unsigned int marker2 = 0;
unsigned int retPos = 0;
unsigned int enteringPos = 0;
bool shaderValid = false;
String errorString = "<No errors>";
char shader[MAX_SHADERSOURCE_LENGTH] = {0};
bool isRunning = false;
double runStartTime = 0;
float currentWindowWidth = 10;
float currentWindowHeight = 10;
GLuint glTex = 0;
int portion = 0;
Array<int> portionPositions;
float lastDuration = 0;
int divider = 4;

extern GLboolean currentKeyShift;

int window_width = 1024;
int window_height = 768;
int window_depth = 32;

String toBetterNumber(const String &n) {
  if (n.endsWith("i")) return n.substr(0,n.length()-1);
  if (n == ".") return n;
  String n2 = n;
  for (int j = 0; j < n2.length(); j++) {
    if (n2[0] != '0') break;
    n2.erase(0,1);
  }
  int pointDivider = 1;
  bool hasPoint = false;
  for (int i = n2.length()-1; i >= 0; i--) {
    if (n2[i]!='.') pointDivider*=10;
    if (n2[i]=='.') {hasPoint = true; n2.erase(i,1); break;}
  }
  if (n2.empty()) return "R(0,1)";
  if (!hasPoint) return String("R(") + n2 + ",1)";
  return String("R(") + n2 + "," + String::fromInt(pointDivider) + ")";
}

void addShaderIntoFile(FILE *out) {
  // we can't have float constants here, since they would be added to the exe file as additional data
  int l = strlen(shader);
  bool inNumber = false;
  int inArray = 0;
  String number = "";
  for (int i = 0; i < l; i++) {
    char c = shader[i];
    if (c == '[') inArray++;
    if (c == ']') inArray--;
    if (inArray == 0) {
      if ((c >= '0' && c <= '9')||c=='.') {
        bool wasNoNumber = false;
        if (!inNumber) {
          if (i > 0) {
            char cBefore = shader[i-1];
            if (cBefore>='a'&&cBefore<='z') wasNoNumber = true;
            if (cBefore>='A'&&cBefore<='A') wasNoNumber = true;
            if (cBefore=='_') wasNoNumber = true;
          }
        }
        if (!wasNoNumber) inNumber = true;
      } else {
        if (!number.empty()) {
          if (c=='i') {number += "i"; c = ' ';}
          fprintf(out,"%s",toBetterNumber(number).c_str());
        }
        inNumber = false; number = "";
      }
    }
    if (inNumber) {
      number += String::fromChar(c);
    } else {
      if (c == 0x0d || c == 0x0a) {
        fprintf(out,"\n");
        if (i+1<l) {
          if (c == 0x0d && shader[i+1]==0x0a) i++;
          if (c == 0x0a && shader[i+1]==0x0d) i++;
        }
      } else {
        fprintf(out,"%c",c);
      }
    }
    fflush(out);
  }
  if (!number.empty()) fprintf(out,"%s",toBetterNumber(number).c_str());
  fprintf(out,";");
}

void loadShader(const String &fileName) {
  FILE *in = fopen(fileName.c_str(),"rb");
  if (in != NULL) {
    fseek(in,0,SEEK_END);
    int fileSize = ftell(in);
    fseek(in,0,SEEK_SET);
    if (fileSize > MAX_SHADERSOURCE_LENGTH-1) fileSize = MAX_SHADERSOURCE_LENGTH-1;
    fread(shader,1,fileSize,in);
    shader[fileSize] = 0;
    fclose(in);
  }
}

void saveShader(const String &fileName) {
  FILE *out = fopen(fileName.c_str(),"wb");
  int l = strlen(shader);
  fwrite(shader,1,l,out);
  fclose(out);
}

void compile() {

  FILE *out = fopen(OBJ_C_FILENAME,"w"); if (out == NULL) return;
  unsigned int markerStart = 0x21234567; unsigned int markerEnd = 0x67654321;
  fprintf(out,"#define __SHADERON__\n");
  fprintf(out,"#include \"%s\"\n", KERNELSTRUCTURE_FILENAME);
  fprintf(out,"void pixelShader()\n");
  fprintf(out,"{\n");
  fprintf(out,"  volatile unsigned int ptrInt = 0x%08x;\n",markerStart);
  fprintf(out,"  DLSL_BAG *bag = (DLSL_BAG*)ptrInt;\n");
  fprintf(out,"  float time = bag->timeInSeconds;\n");
  fprintf(out,"  DLSL_VEC4 coords = bag->inputScreenCoordinate;\n");
  fprintf(out,"  DLSL_VEC4 dimensions = bag->inputScreenDimensions;\n");
  fprintf(out,"  DLSL_VEC4 fragment = bag->outputColor;\n");
  addShaderIntoFile(out);
  fprintf(out,"  bag->outputColor = fragment;\n");
  fprintf(out,"  ptrInt = 0x%08x;\n",markerEnd);
  fprintf(out,"}\n");
  fprintf(out,"void main(int argc, const char *argv[])\n");
  fprintf(out,"{\n");
  fprintf(out,"  pixelShader();\n");
  fprintf(out,"}\n");
  fclose(out);

#ifdef __WATCOMC__
  glDone();
  system("wcl386.exe /W0 /mf /fe=" OBJ_EXE_FILENAME " " OBJ_C_FILENAME " >" OBJ_ERR_FILENAME);
  glVesa(window_width,window_height,window_depth);
#endif

  FILE *in = fopen(OBJ_EXE_FILENAME,"rb");
  shaderCodeArray.clear();
  errorString = "<No errors>";
  marker1 = 0; marker2 = 0;
  if (in != NULL) {
    fseek(in,0,SEEK_END);
    shaderCodeArray.resize(ftell(in));
    fseek(in,0,SEEK_SET);
    fread(&shaderCodeArray[0],1,shaderCodeArray.size(),in);
    fclose(in);
    for (int i = 0; i < shaderCodeArray.size(); i++) {
      int same1 = 0; int same2 = 0;
      for (int j = 0; j < 4; j++) {
        if (i+j >= shaderCodeArray.size()) break;
        if (shaderCodeArray[i+j] == ((markerStart>>(j*8)) & 0xff)) same1++;
        if (shaderCodeArray[i+j] == ((markerEnd>>(j*8)) & 0xff)) same2++;
      }
      if (same1 == 4) {marker1 = i; i += 3;}
      if (same2 == 4) {marker2 = i; i += 3;}
    }
  } else {
    in = fopen(OBJ_ERR_FILENAME,"rb");
    if (in != NULL) {
      fseek(in,0,SEEK_END);
      errorString.resize(ftell(in));
      fseek(in,0,SEEK_SET);
      fread(&errorString[0],1,errorString.length(),in);
      fclose(in);
    } else {
      errorString = "There was an error but no error file found\n";
    }
    in = fopen(OBJ_C_FILENAME,"rb");
    if (in != NULL) {
      fseek(in,0,SEEK_END);
      int k = errorString.size()-1;
      int l = ftell(in);
      errorString.resize(k+l);
      fseek(in,0,SEEK_SET);
      fread(&errorString[k],1,l,in);
      fclose(in);
    }
  }
  //remove(OBJ_C_FILENAME); remove(OBJ_ERR2_FILENAME);
  remove(OBJ_OBJ_FILENAME); remove(OBJ_EXE_FILENAME); remove(OBJ_ERR_FILENAME);
  retPos = 0;
  if (marker2 != 0) {
    for (int i = 0; i < marker2 + 10; i++) {
      if (i < shaderCodeArray.size()) if (shaderCodeArray[i] == OPC_RET_NEAR) {retPos = i; break;}
    }
  }
  enteringPos = 0;
  if (marker1 != 0) {
    // sadly this here is majorly unsafe
    for (int i = marker1; i >= 0; i--) {
      if (shaderCodeArray[i] == OPC_CALL) {enteringPos = i; break;}
    }
    // there is a call to __CHK and before there is a push (on WatcomC++11)
    if (enteringPos != 0) enteringPos -= 5;
  }
  shaderValid = marker1 != 0 && marker2 != 0 && retPos != 0 && enteringPos != 0;
  isRunning = false;
}

typedef void (*ShaderFunction)();

unsigned int callShaderForPixel(int x, int y, unsigned int backgroundColor) {
  if (!shaderValid) return 0xff000000;
  ShaderFunction fun = (ShaderFunction)&shaderCodeArray[enteringPos];
  unsigned int *dest = (unsigned int*)&shaderCodeArray[marker1]; *dest = (unsigned int)&bag;
  int w = glGetTextureWidth(glTex);
  int h = glGetTextureHeight(glTex);
  bag.inputScreenCoordinate.x = (float)x / w;
  bag.inputScreenCoordinate.y = (float)y / h;
  bag.outputColor.x = (float)(backgroundColor & 255)/255.f;
  bag.outputColor.y = (float)((backgroundColor>>8) & 255)/255.f;
  bag.outputColor.z = (float)((backgroundColor>>16) & 255)/255.f;
  bag.outputColor.w = (float)((backgroundColor>>24) & 255)/255.f;
  fun();
  int r = (int)(bag.outputColor.x * 255.0);
  int g = (int)(bag.outputColor.y * 255.0);
  int b = (int)(bag.outputColor.z * 255.0);
  int a = (int)(bag.outputColor.w * 255.0);
  if (r < 0) r = 0;
  if (g < 0) g = 0;
  if (b < 0) b = 0;
  if (a < 0) a = 0;
  if (r > 255) r = 255;
  if (g > 255) g = 255;
  if (b > 255) b = 255;
  if (a > 255) a = 255;
  return r|(g<<8)|(b<<16)|(a<<24);
}

void resizeScreen(int width, int height) {
  glBindTexture(GL_TEXTURE_2D,glTex);
  glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA, width, height, 0, GL_RGBA, GL_BYTE, NULL);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glBindTexture(GL_TEXTURE_2D,0);
  portionPositions.resize(width*height);
  for (int k = 0; k < width * height; k++) portionPositions[k] = k;
  srand(0);
  for (int j = 0; j < width * height * 4; j++) {
    int x0 = rand() % width;
    int x1 = rand() % width;
    int y0 = rand() % height;
    int y1 = rand() % height;
    int t = portionPositions[x0+y0*width];
    portionPositions[x0+y0*width] = portionPositions[x1+y1*width];
    portionPositions[x1+y1*width] = t;
  }
}

bool processPortion(float maxDuration) {
  int w = glGetTextureWidth(glTex);
  int h = glGetTextureHeight(glTex);
  unsigned int *p = glGetTexturePointer(glTex);
  double start = glSeconds();
  while(fabs(glSeconds()-start)<maxDuration) {
    if (portion >= w*h) break;
    int sx = portionPositions[portion] % w;
    int sy = portionPositions[portion] / w;
    unsigned int rgba = callShaderForPixel(sx,sy,0xff000000);
    p[sx+sy*w] = rgba;
    portion++;
  }
  return portion >= w * h;
}

volatile float _frac(volatile float x) {return x-floor(x);}
volatile float _trunc(volatile float x) {return floor(x);}
volatile float _round(volatile float x) {return floor(x+0.5);}
volatile float _floor(volatile float x) {return floor(x);}
volatile float _ceil(volatile float x) {return ceil(x);}
volatile float _sin(volatile float x) {return sin(x);}
volatile float _cos(volatile float x) {return cos(x);}
volatile float _abs(volatile float x) {return fabs(x);}
volatile float _sqrt(volatile float x) {return sqrt(x);}
volatile float _atan(volatile float x) {return atan(x);}
volatile float _saturate(volatile float x) {return x < 0 ? 0 : (x > 1 ? 1 : x);}
volatile float _log(volatile float x) {return log(x);}
volatile float _mod(volatile float x, volatile float y) {return fmod(x,y);}
volatile float _max(volatile float x, volatile float y) {return x > y ? x : y;}
volatile float _min(volatile float x, volatile float y) {return x < y ? x : y;}
volatile float _atan2(volatile float x, volatile float y) {return atan2(x,y);}
volatile float _pow(volatile float x, volatile float y) {return pow(x,y);}
volatile float _R(volatile int x, volatile int y) {return (float)((double)x/(double)y);}
volatile float _clamp(volatile float x, volatile float y, volatile float z) {return x < y ? y : (x > z ? z : x);}
volatile float _mix(volatile float x, volatile float y, volatile float z) {return (y-x)*z+x;}
volatile float _lerp(volatile float x, volatile float y, volatile float z) {return (y-x)*z+x;}

int main(int argc, const char *argv[]) {

  bag.__frac = _frac;
  bag.__trunc = _trunc;
  bag.__round = _round;
  bag.__floor = _floor;
  bag.__ceil = _ceil;
  bag.__sin = _sin;
  bag.__cos = _cos;
  bag.__abs = _abs;
  bag.__sqrt = _sqrt;
  bag.__atan = _atan;
  bag.__saturate = _saturate;
  bag.__log = _log;
  bag.__mod = _mod;
  bag.__max = _max;
  bag.__min = _min;
  bag.__atan2 = _atan2;
  bag.__pow = _pow;
  bag.__R = _R;
  bag.__clamp = _clamp;
  bag.__mix = _mix;
  bag.__lerp = _lerp;

  glWatcomPrecisionTimer(GL_TRUE);
  if (!glVesa(window_width, window_height, window_depth)) {
    window_depth = 16;
    if (!glVesa(window_width,window_height,window_depth)) {
      printf("Could not init graphics mode %dx%d with %dbit color depth.\n",window_width,window_height,window_depth);
      return 0;
    }
  }
  glRefresh();
  InitImGui(glFrameBufferWidth,glFrameBufferHeight);

  glClearColor(1,1,1,0);

  glGenTextures(1,&glTex);
  resizeScreen(10,10);

  bool quit = false;
  while(!quit) {

    if (currentKeyShift && currentKey == GL_VK_ESCAPE) quit = true;

    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
  
    ImGuiNewFrame();

    int w = glFrameBufferWidth / 2;
    int h = glFrameBufferHeight / 2;

    if (fileDialog.doDisplay) {
      if (fileDialog.display()) {
        if (!fileDialog.currentSelectedFile.empty()) {
          if (fileDialog.doLoad) 
            loadShader(fileDialog.currentSelectedFile);
          else
            saveShader(fileDialog.currentSelectedFile);
        }
      }
    } else {
      ImGui::Begin("WatcomC Shaderedit");
      if (ImGui::Button("Load")) fileDialog.open(true);
      ImGui::SameLine();
      if (ImGui::Button("Save")) fileDialog.open(false);
      ImGui::SameLine();
      if (ImGui::Button("Clear")) sprintf(shader,"");
      ImGui::SameLine();
      if (ImGui::Button("Exit")) quit = true;
      ImGui::SameLine();
      ImGui::Text("%s",currentTimeString().c_str());
      ImGui::Text("Pixel shader source (DLSL)");
      ImGui::InputTextMultiline("##SHADERSOURCE",shader,MAX_SHADERSOURCE_LENGTH,ImVec2(w,h/2));
      ImGui::Text("Usable variables");
      ImGui::Text("fragment (fragment.r = 1); float t = time; coords (float screenX = coords.x)");
      ImGui::Text("dimensions (screenWidth = dimensions.x)");
      ImGui::Text("No functions or global scope stuff allowed, maybe use macros instead.");
      ImGui::PushItemWidth(7*4);
      ImGui::Text("Divider"); ImGui::SameLine(); ImGui::InputInt("##DIVIDER",&divider,0,0); if (divider<1) divider = 1;
      ImGui::PopItemWidth();
      ImGui::SameLine();
      if (ImGui::Button("Compile")) compile();
      if (shaderValid) {
        ImGui::SameLine();
        if (ImGui::Button(isRunning?"Stop##RUN":"Run##RUN")) {
          if (!isRunning) {
            runStartTime = glSeconds();
            int w = (int)currentWindowWidth;
            int h = (int)currentWindowHeight;
            w /= divider;
            h /= divider;
            if (w < 1) w = 1;
            if (h < 1) h = 1;
            resizeScreen(w,h);
            bag.inputScreenDimensions.x = w;
            bag.inputScreenDimensions.y = h;
            isRunning = true;
            portion = 0;
          } else {
            lastDuration = glSeconds() - runStartTime;
            isRunning = false;
          }
        }
      }
      ImGui::SameLine();
      ImGui::Text("%.02f %d:%d",isRunning ? ((float)(glSeconds()-runStartTime)) : lastDuration,glGetTextureWidth(glTex),glGetTextureHeight(glTex));
      ImGui::Text("Error window");
      ImGui::PushStyleColor(ImGuiCol_ChildWindowBg,ImVec4(0.25,0.25,0.25,1));
      ImGui::BeginChild("Errors",ImVec2(w,h/3));
      ImGui::TextWrapped("%s",errorString.c_str());
      ImGui::EndChild();
      ImGui::PopStyleColor();
      ImGui::End();

      ImGui::Begin("Shader image",NULL,ImVec2(glFrameBufferWidth/2,glFrameBufferHeight/2));
      ImVec2 a = ImGui::GetWindowContentRegionMin();
      ImVec2 b = ImGui::GetWindowContentRegionMax();
      currentWindowWidth = b.x - a.x;
      currentWindowHeight = b.y - a.y;
      ImGui::Image((ImTextureID)glTex,ImVec2(currentWindowWidth,currentWindowHeight));
      ImGui::End();
    }
    
    ImGui::Render();

    if (isRunning) {if (processPortion(1.f/30.f)) {isRunning = false; lastDuration = glSeconds() - runStartTime;}}
      
    glRefreshMasked();
  }

  glDone();
  return 0;
}

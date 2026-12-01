// a little json file viewer (utf8 text) nothing too special, but if you have json files
// and a good utf8 font (.ttf) than you maybe may view your file with this imperfect viewer.
// it's more or less somehow an "inhouse" tool of Puls4r. (and maybe you should could code a simple viewer for your pleasure)
// this app is just for fun and may not work with any json
// there should (maybe) be a test.jsn supplied with this file
#include "ARRAY.HPP"
#include "STRING.HPP"
#include "HASHMAP.HPP"
#include "UTF8.HPP"
#include "GL.H"
#include "IMGUI.H"
#include "IMGUIGL.HPP"
#define STB_TRUETYPE_IMPLEMENTATION
#include "STBTTF.HPP"
#include <conio.h>

#define XRES 1024
#define YRES 768
#define BPP 16 // COLOR DEPTH

const char *fontFileName = "ALPHPROT.TTF";
//const char *fontFileName = "QUIVIRA.TTF"; // completely public domain open source UTF font QUIVIRA.TTF
unsigned int textColor = 0xff000000;
double areaGranularityX = 512.0;
double areaGranularityY = 512.0;
double indentWidth = 0.5;

class Glyph {
public:
  Glyph() : codepoint(-1), glyphIndex(-1), w(0), h(0), pitch(0), pixels(NULL), advanceWidth(0), leftSideBearing(0), baseLine(0), ix0(0), iy0(0), ix1(0), iy1(0), scaleX(0), scaleY(0) {;}
  ~Glyph() {if (pixels != NULL) {delete[] pixels; pixels = NULL;}}
  int codepoint;
  int glyphIndex;
  int w,h,pitch;
  unsigned char *pixels;
  int advanceWidth;
  int leftSideBearing;
  double baseLine;
  int ix0,iy0,ix1,iy1;
  float scaleX,scaleY;
};

HashMap<int, Glyph*> usedGlyphs;
int glyphMinX = 0, glyphMinY= 0, glyphMaxX = 0, glyphMaxY= 0;

class Entity {
public:
  Entity() : x(0), y(0), codepoint(0), textColor(0xff000000), textIndex(0) {;}
  float x,y;
  int codepoint;
  unsigned int textColor;
  int textIndex;
};

class Area {
public:
  Array<Entity> entities;
  double x0,y0,x1,y1;
};

Array<Area*> areas;

Array<unsigned char> fontData;
stbtt_fontinfo font;
float fontSize = 18;

double aspectRatio = 16.0/9.0;
double documentHeight = 0;
double lineHeight = 0;

int textRegionX0 = 0, textRegionY0 = 48, textRegionX1 = XRES, textRegionY1 = YRES;

float scrollX = 0, scrollY = 0;
bool update = true;
int letterToScrollTo = -1;
int mouseOnIndex = -1;

char toSearch[1024];

void scanUTF8ForGlyphs(const Array<int> &utf32) {
  for (int j = 0; j < (int)utf32.size(); j++) {
    int codepoint = utf32[j];
    if (!usedGlyphs.has(codepoint)) {
      Glyph *glyph = new Glyph();
      glyph->codepoint = codepoint;
      glyph->glyphIndex = stbtt_FindGlyphIndex(&font, codepoint);
      usedGlyphs[codepoint] = glyph;
    }
  }
}

void loadFont(const char *fileName) {
  FILE *in = fopen(fileName,"rb");
  if (in == NULL) {
    printf("Error reading font file:<%s>\n",fileName);
    exit(0);
  }
  fseek(in,0,SEEK_END);
  fontData.resize(ftell(in));
  fseek(in,0,SEEK_SET);
  fread(&fontData[0],1,fontData.size(),in);
  fclose(in);
  if (!stbtt_InitFont(&font, &(fontData[0]), stbtt_GetFontOffsetForIndex(&(fontData[0]),0))) {
    printf("TTF font file seems to be corrupt or invalid:<%s>\n",fileName);
  }
}

void createGlyphImages(float fontHeightInPixels) {
  float scale = stbtt_ScaleForPixelHeight(&font, fontHeightInPixels); 
  float scaleX = scale / (double)aspectRatio * XRES / YRES, scaleY = scale;
  float shiftX = 0, shiftY = 0;
  glyphMinX = 1000000; glyphMinY = 1000000; glyphMaxX = -1000000; glyphMaxY = -1000000;
  Array<int> codepoints = usedGlyphs.keys();
  Array<unsigned char> buffer;
  int ascent; stbtt_GetFontVMetrics(&font, &ascent,0,0); double baseLine = ascent*scaleY; lineHeight = baseLine;
  for (int i = 0; i < (int)codepoints.size(); i++) {
    Glyph *glyph = usedGlyphs[codepoints[i]];
    glyph->baseLine = baseLine;
    int codepoint = codepoints[i];
    stbtt_GetCodepointHMetrics(&font, codepoint, &glyph->advanceWidth, &glyph->leftSideBearing); 
    stbtt_GetCodepointBitmapBoxSubpixel(&font, codepoint, scaleX, scaleY, shiftX, shiftY, &glyph->ix0, &glyph->iy0, &glyph->ix1, &glyph->iy1);
    int w = glyph->ix1 - glyph->ix0; int h = glyph->iy1 - glyph->iy0; int pitch = w; 
    glyph->pitch = pitch; glyph->w = w; glyph->h = h; glyph->scaleX = scaleX; glyph->scaleY = scaleY;
    if (glyph->pixels != NULL) {delete glyph->pixels; glyph->pixels = NULL;}
    if (w <= 0 || h <= 0) continue;
    glyph->pixels = new unsigned char[w*h];
    stbtt_MakeCodepointBitmapSubpixel(&font,&glyph->pixels[0],w,h,pitch,scaleX,scaleY,shiftX,0,(int)codepoint);
    int x0 = glyph->ix0; int y0 = glyph->iy0 + glyph->baseLine;
    int x1 = glyph->ix1; int y1 = glyph->iy1 + glyph->baseLine;
    if (x0 < glyphMinX) glyphMinX = x0;
    if (y0 < glyphMinY) glyphMinY = y0;
    if (x1 > glyphMaxX) glyphMaxX = x1;
    if (y1 > glyphMaxY) glyphMaxY = y1;
  }
}

void drawGlyph(float xpos,float ypos, Glyph *glyph, int color, int textIndex) {
  bool isSelected = (int)(color>>24)==0x77;
  int r1 = color & 255;
  int g1 = (color>>8) & 255;
  int b1 = (color>>16) & 255;
  for (int y = 0; y < glyph->h; y++) {
    for (int x = 0; x < glyph->w; x++) {
      int xd = x + (int)floor(xpos) + glyph->ix0 + textRegionX0;
      int yd = y + (int)floor(ypos) + glyph->iy0 + glyph->baseLine + textRegionY0;
      if (xd < textRegionX0 || xd >= textRegionX1 || yd < textRegionY0 || yd >= textRegionY1) continue;
      if ((int)mouseX==xd && (int)mouseY==yd) mouseOnIndex = textIndex;
      unsigned int col = glFrameBuffer[xd+yd*glFrameBufferWidth];
      unsigned char val = glyph->pixels[x+y*glyph->pitch];
      int r0 = col & 255;
      int g0 = (col>>8) & 255;
      int b0 = (col>>16) & 255;
      if (isSelected) r0 = 0x40;
      int r = ((r1 - r0)*val)/255+r0;
      int g = ((g1 - g0)*val)/255+g0;
      int b = ((b1 - b0)*val)/255+b0;
      glFrameBuffer[xd+yd*glFrameBufferWidth] = r|(g<<8)|(b<<16)|(col & 0xff000000);
    }
  }
}

void advanceGlyph(Glyph *glyph, int codepointNext, double *x, double *y, double x0, double y0) {
  (void)(y0); // UNUSED
  *x += glyph->advanceWidth * glyph->scaleX;
  if (codepointNext != 0) *x += glyph->scaleX*stbtt_GetCodepointKernAdvance(&font, glyph->codepoint, codepointNext);
  if (codepointNext == 0x0d || codepointNext == 0x0a) {
    *x = x0;
    *y += glyph->baseLine;
  }
}

void insertGlyph(float x, float y, int codepoint, unsigned int color, int index) {
  int found = -1;
  int areaX0 = (int)floor(x / areaGranularityX);
  int areaY0 = (int)floor(y / areaGranularityY);
  for (int i = 0; i < (int)areas.size(); i++) {
    Area *here = areas[i];
    int areaX1 = (int)floor(here->x0 / areaGranularityX);
    int areaY1 = (int)floor(here->y0 / areaGranularityY);
    if (areaX0 == areaX1 && areaY0 == areaY1) {found = i; break;}
  }
  Area *area = NULL;
  if (found >= 0) area = areas[found]; else {
    area = new Area();
    area->x0 = areaX0 * areaGranularityX; area->y0 = areaY0 * areaGranularityY;
    area->x1 = area->x0 + areaGranularityX; area->y1 = area->y0 + areaGranularityY;
    areas.push_back(area);
  }
  Entity e; e.x = x; e.y = y; e.codepoint = codepoint; e.textColor = color; e.textIndex = index; area->entities.push_back(e);
}

Array<int> indents;
Array<int> lines;
Array<unsigned int> textColors;
Array<unsigned int> textColors0;

void regenText(const Array<int> &text) {
  areas.clear();
  double xp = 0, yp = 0; double x = xp, y = yp;
  Array<Entity> allLetters;
  for (int j = 0; j < (int)text.size(); j++) {
    if (letterToScrollTo == j) {scrollY = -y; letterToScrollTo = -1;}
    int line = lines[j];
    int indent = ((unsigned int)line - 1) < (unsigned int)indents.size() ? indents[line - 1] : 0;
    int codepoint = text[j]; if (codepoint == 0x0d || codepoint == 0x0a) continue;
    unsigned int color = textColors[j];
    if (usedGlyphs.has(codepoint)) {
      Glyph *glyph = usedGlyphs[codepoint];
      insertGlyph(x + indent * indentWidth * fontSize,y,glyph->codepoint, color,j);
      int nextCodepoint = 0; if (j < (int)text.size() - 1) nextCodepoint = text[j+1];
      advanceGlyph(glyph,nextCodepoint,&x,&y,xp,yp);
    }
  }
  documentHeight = y;
}

void blitAreas(int xp, int yp) {
  mouseOnIndex = -1;
  int maxRadX = abs(glyphMinX) > abs(glyphMaxX) ? abs(glyphMinX) : abs(glyphMaxX);
  int maxRadY = abs(glyphMinY) > abs(glyphMaxY) ? abs(glyphMinY) : abs(glyphMaxY);
  glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
  for (int i = 0; i < (int)areas.size(); i++) {
    Area *a = areas[i];
    if (xp + a->x1 + maxRadX <= textRegionX0) continue;
    if (yp + a->y1 + maxRadY <= textRegionY0) continue;
    if (xp + a->x0 - maxRadX >= textRegionX1) continue;
    if (yp + a->y0 - maxRadY >= textRegionY1) continue;
    for (int j = 0; j < (int)a->entities.size(); j++) {
      Entity *e = &a->entities[j]; int codepoint = e->codepoint;
      if (usedGlyphs.has(codepoint)) {
        Glyph *glyph = usedGlyphs[codepoint]; drawGlyph(e->x+xp,e->y+yp,glyph,e->textColor,e->textIndex);
      }
    }
  }
  int w = 16;
  int h = 6;
  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
      int x2 = glFrameBufferWidth - w + x;
      int y2 = -yp * glFrameBufferHeight / documentHeight + y;
      if ((unsigned int)x2 < (unsigned int)glFrameBufferWidth && (unsigned int)y2 < (unsigned int)glFrameBufferHeight) glFrameBuffer[x2+y2*glFrameBufferWidth] = 0xff000000;
    }
  }
}

void prepareJson(Array<int> &text) {
  lines.clear(); indents.clear();
  int inString = 0;
  int slashCount = 0;
  int indent = 0;

  for (int i = 0; i < (int)text.size(); i++) {
    if (text[i] == 0x0d || text[i] == 0x0a) {
      text.erase(i,1);
      i--;
    }
  }

  unsigned int baseColor = textColor;
  unsigned int commaColor = 0xff0000ff;
  unsigned int closureColor = 0xff808000;
  unsigned int stringColor = 0xff404040;
  unsigned int stringClosureColor = 0xff8080ff;

  // this here is majorly imperfect. The lines aren't continuos here.
  for (int j = 0; j < (int)text.size(); j++) {
    lines.push_back((int)indents.size());
    textColors.push_back(inString ? stringColor : baseColor);
    if (kbhit()) exit(0);
    int codepoint = text[j]; if (codepoint == 0x0d || codepoint == 0x0a) continue;
    int nextCodepoint = 0; if (j < (int)text.size() - 1) nextCodepoint = text[j+1];
    if (inString == 0) {
      slashCount = 0;
      if (codepoint == '"') {inString++; textColors[j] = stringClosureColor; continue;}
      if (codepoint == '{' || codepoint == '[') {
        indent++;
        text.insert(0x0d,j+0); text.insert(0x0a,j+1); text.insert(0x0d,j+3); text.insert(0x0a,j+4);
        lines.push_back((int)indents.size()); lines.push_back((int)indents.size());
        textColors.push_back(baseColor); textColors.push_back(closureColor);
        indents.push_back(indent);
        lines.push_back((int)indents.size()); lines.push_back((int)indents.size());
        textColors.push_back(baseColor); textColors.push_back(baseColor);
        j += 4;
        continue;
      }
      if (codepoint == '}' || codepoint == ']') {
        indent--;
        indents.push_back(indent);
        text.insert(0x0d,j+0); text.insert(0x0a,j+1); text.insert(0x0d,j+3); text.insert(0x0a,j+4);
        lines.push_back((int)indents.size()); lines.push_back((int)indents.size()); lines.push_back((int)indents.size()); lines.push_back((int)indents.size());
        textColors.push_back(baseColor); textColors.push_back(closureColor); textColors.push_back(baseColor); textColors.push_back(baseColor);
        j += 4;
        continue;
      }
      if (codepoint == ',') {
        indents.push_back(indent);
        text.insert(0x0d,j+1); text.insert(0x0a,j+2);
        lines.push_back((int)indents.size()); lines.push_back((int)indents.size());
        textColors[j] = commaColor;
        textColors.push_back(baseColor); textColors.push_back(baseColor);
        j += 2;
        continue;
      }
    }
    if (inString != 0) {
      if (((slashCount & 1)==0) && codepoint == '"') {inString--; slashCount = 0; textColors[j] = stringClosureColor; continue;}
      if (codepoint == '\\') {slashCount++; continue;} else slashCount = 0;
    }  
    if (nextCodepoint == 0x0d || nextCodepoint == 0x0a) indents.push_back(indent);
  }
  textColors0 = textColors;
}

void search(const char *toSearch, Array<int> &text) {
  textColors = textColors0;
  int l = strlen(toSearch); if (l == 0) return;
  bool first = true;
  for (int i = 0; i < (int)text.size(); i++) {
    bool found = l != 0;
    for (int j = 0; j < l; j++) {
      int k = j + i;
      if (k >= (int)text.size()) {found = false; break;}
      if (text[k] != toSearch[j]) {found = false; break;}
    }
    if (found) {
      for (int j = 0; j < l; j++) {
        int k = j + i; if (k < (int)text.size()) {textColors[k] = 0x770000ff;}
      }
      i += l - 1;
      if (first) {letterToScrollTo = i;}
      first = false;
    } else {textColors[i] = 0xff808080;}
  }
}

String toolTipText = "";

void getToolTipText(const Array<int> &text) {
  toolTipText = "";
  if (mouseOnIndex < 0) return;
  int start = mouseOnIndex;
  int end = mouseOnIndex;
  {for (int i = mouseOnIndex; i >= 0; i--) {
    if (text[i] == 0x0d || text[i] == 0x0a) break;
    start = i;
  }}
  {for (int i = mouseOnIndex; i < (int)text.size(); i++) {
    end = i;
    if (text[i] == 0x0d || text[i] == 0x0a) break;
  }}
  toolTipText.resize(end-start);
  {for (int i = start; i < end; i++) {
    toolTipText[i-start] = (unsigned char)(text[i]<128 ? text[i] : '?');
  }}
}

int main(int argc, const char *argv[]) {

  if (argc != 2) {
    printf("usage: APP_JSON.EXE <UTF8JSONFILE>\n");
    return 0;
  }

  FILE *in = fopen(argv[1],"rb");
  if (in == NULL) {
    printf("Error reading file:<%s>\n",argv[1]);
    return 0;
  }
  printf("Reading file:<%s>\n",argv[1]);
  Array<char> file;
  fseek(in,0,SEEK_END);
  file.resize(ftell(in)+1);
  fseek(in,0,SEEK_SET);
  fread(&file[0],1,file.size()-1,in);
  file[file.size()-1] = 0x00;
  fclose(in);
  printf("Converting to 32 bit\n");
  Array<int> utf32;
  utf8_int8_t *k = (utf8_int8_t *)&file[0]; int l = (int)utf8len(k);
  for (int j = 0; j < l; j++) {
    int codepoint; k = utf8codepoint(k, (utf8_int32_t*)&codepoint);
    utf32.push_back(codepoint);
    if (kbhit()) exit(0);
  }
  printf("Preparing json\n");
  prepareJson(utf32);

  printf("Loading font\n");
  loadFont(fontFileName);
  printf("Scanning glyphs\n");
  scanUTF8ForGlyphs(utf32);
  printf("The file uses %d distinct UTF characters\n",(int)usedGlyphs.keys().size());
  printf("Creating glyph images\n");
  createGlyphImages(fontSize);
  printf("Creating text representation\n");
  regenText(utf32);

  printf("Starting up.\n");
  glWatcomPrecisionTimer(GL_TRUE);
  if (!glVesa(XRES, YRES, BPP)) {
    printf("Could not init graphics mode %dx%d with %dbit color depth.\n",XRES,YRES,BPP);
    return 0;
  }
  glRefresh();
  InitImGui(glFrameBufferWidth,glFrameBufferHeight);

  glClearColor(1,1,1,0);
  glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);

  bool quit = false;
  update = true;
  while(!quit) {

    if (currentKey == GL_VK_ESCAPE || currentKey == GL_VK_END) quit = true;
    if (currentKey == GL_VK_LEFT) {update = true; scrollX += glFrameBufferWidth/5;}
    if (currentKey == GL_VK_RIGHT) {update = true; scrollX -= glFrameBufferWidth/5;}
    if (currentKey == GL_VK_UP) {update = true; scrollY += glFrameBufferHeight/5;}
    if (currentKey == GL_VK_DOWN) {update = true; scrollY -= glFrameBufferHeight/5;}
    if (currentKey == GL_VK_PAGEUP) {update = true; scrollY += glFrameBufferHeight;}
    if (currentKey == GL_VK_PAGEDOWN) {update = true; scrollY -= glFrameBufferHeight;}
    if (currentKey == ' ') {update = true; scrollX = scrollY = 0;}

    if (mouseDeltaX != 0 || mouseDeltaY != 0) update = true;

    if (ImGui::IsMouseDown(0)) {
      if (mouseX > glFrameBufferWidth - 16) {
        update = true;
        scrollY = -documentHeight * mouseY / glFrameBufferHeight;
      }  else {
        update = true;
        scrollX += mouseDeltaX;
        scrollY += mouseDeltaY;
      }
    }

    if (scrollX > 0) scrollX = 0;
    if (scrollY > 0) scrollY = 0;

    if (update) {blitAreas(scrollX, scrollY); getToolTipText(utf32); update = false;}

    ImGuiNewFrame();

    ImGui::SetNextWindowPos(ImVec2(0,0));
    ImGui::SetNextWindowSize(ImVec2(glFrameBufferWidth,48));
    ImGui::Begin("WINDOW",NULL,ImGuiWindowFlags_NoTitleBar|ImGuiWindowFlags_NoResize|ImGuiWindowFlags_NoMove|ImGuiWindowFlags_NoCollapse);
    ImGui::PushItemWidth(7*20);
    ImGui::Text("16:9"); bool is = aspectRatio != 1.0; ImGui::SameLine(); if (ImGui::Checkbox("##IS",&is)) {aspectRatio = is ? 16.0/9.0 : 1.0;createGlyphImages(fontSize); regenText(utf32); update = true;}
    ImGui::SameLine();ImGui::Text("Font size"); ImGui::SameLine(); ImGui::InputFloat("##FONTSIZE", &fontSize,0,2); if (fontSize < 2) fontSize = 2; if (fontSize > 256) fontSize = 256;
    ImGui::SameLine(); if (ImGui::Button("Update font size##SETSIZE")) {createGlyphImages(fontSize); regenText(utf32); update = true;}
    ImGui::SameLine(); ImGui::Text("%s", argv[1]);
    ImGui::Text("Search"); ImGui::SameLine(); ImGui::InputText("##SEARCH",toSearch,1024);
    ImGui::SameLine(); if (ImGui::Button("Search")) {search(toSearch, utf32); regenText(utf32); update = true;}
    ImGui::SameLine(); if (ImGui::Button("Clear")) {sprintf(toSearch,"%s","");search(toSearch, utf32); regenText(utf32); update = true;}
    ImGui::PopItemWidth();

    if (!toolTipText.empty()) {
      ImGui::SetNextWindowSize(ImVec2(glFrameBufferWidth/3,glFrameBufferHeight/3));
      ImGui::BeginTooltip();
      ImGui::TextWrapped("%s",toolTipText.c_str());
      ImGui::EndTooltip();
    }

    ImGui::End();

    ImGui::Render();
      
    glRefreshMasked();
  }

  glDone();
  return 0;
}

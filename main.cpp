/*
 * ============================================================
 *  CSE422 - Computer Graphics Lab  |  Spring 2026
 *  Project: "Forza Horizon-99" - Interactive Car Racing Game
 *  Windows / Code::Blocks / MinGW / FreeGLUT READY VERSION
 * ============================================================
 *
 *  TEAM CONTRIBUTIONS:
 *  [Member 1] Background   - Sky, road, DDA lane markings, clouds, trees
 *  [Member 2] Player Car   - Car body, Midpoint Circle wheels, movement
 *  [Member 3] Enemy Cars   - Enemy drawing, Bresenham outlines, movement
 *  [Member 4] HUD & UI     - Score, lives, level, all screens
 *  [Member 5] Game Logic   - Collision, explosion, ALL 3 algorithms in collision FX
 *
 *  Controls:
 *    LEFT Arrow / A  : Move left
 *    RIGHT Arrow / D : Move right
 *    SPACE           : Start / Pause / Resume
 *    R               : Restart
 *    ESC             : Quit
 *
 *  Windows Build (MinGW):
 *    g++ main.cpp -o game -lfreeglut -lopengl32 -lglu32 -lgdi32 -lwinmm
 * ============================================================
 */

#ifdef __APPLE__
    #include <GLUT/glut.h>
    #include <OpenGL/gl.h>
    #include <OpenGL/glu.h>
#else
    #include <GL/glut.h>
    #include <GL/gl.h>
    #include <GL/glu.h>
#endif

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PI 3.14159f

/* ==============================
   GAME STATES
   ============================== */
#define STATE_START 0
#define STATE_PLAY  1
#define STATE_PAUSE 2
#define STATE_OVER  3

/* ==============================
   GLOBAL VARIABLES
   ============================== */
int   gameState = STATE_START;
int   score     = 0;
int   lives     = 3;
int   level     = 1;
int   highScore = 0;
int   frameCount = 0;

/* Lane positions */
float laneX[3] = { -12.0f, 0.0f, 12.0f };

/* ==============================
   MEMBER 1 - BACKGROUND
   ============================== */
float dashOffset = 0.0f;

typedef struct {
    float x, y, scale, speed;
} Cloud;

Cloud clouds[4];

void initBackground(void)
{
    clouds[0].x=-25.0f; clouds[0].y=32.0f; clouds[0].scale=1.0f;  clouds[0].speed=0.1f;
    clouds[1].x= 10.0f; clouds[1].y=36.0f; clouds[1].scale=0.7f;  clouds[1].speed=0.03f;
    clouds[2].x= 25.0f; clouds[2].y=30.0f; clouds[2].scale=1.2f;  clouds[2].speed=0.015f;
    clouds[3].x=-10.0f; clouds[3].y=34.0f; clouds[3].scale=0.9f;  clouds[3].speed=0.025f;
    dashOffset = 0.0f;
}

/* DDA Line Algorithm (Member 1) */
void ddaLine(float x1, float y1, float x2, float y2)
{
    float dx = x2 - x1, dy = y2 - y1;
    float adx = dx < 0 ? -dx : dx;
    float ady = dy < 0 ? -dy : dy;
    int steps = (int)(adx > ady ? adx : ady);
    if (steps == 0) return;

    float xi = dx / steps, yi = dy / steps;
    float x = x1, y = y1;

    glBegin(GL_POINTS);
    for (int i = 0; i <= steps; i++) {
        glVertex2f(x, y);
        x += xi;
        y += yi;
    }
    glEnd();
}

void drawSky(void)
{
    glBegin(GL_QUADS);
        glColor3f(0.40f, 0.70f, 0.95f); glVertex2f(-35,-5); glVertex2f(35,-5);
        glColor3f(0.10f, 0.28f, 0.70f); glVertex2f(35,40);  glVertex2f(-35,40);
    glEnd();

    glColor3f(0.20f, 0.55f, 0.15f);
    glBegin(GL_QUADS);
        glVertex2f(-35,-40); glVertex2f(-18,-40); glVertex2f(-18,40); glVertex2f(-35,40);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(18,-40);  glVertex2f(35,-40);  glVertex2f(35,40);  glVertex2f(18,40);
    glEnd();
}

void drawRoad(void)
{
    glColor3f(0.22f, 0.22f, 0.25f);
    glBegin(GL_QUADS);
        glVertex2f(-18,-40); glVertex2f(18,-40); glVertex2f(18,40); glVertex2f(-18,40);
    glEnd();

    glColor3f(0.95f, 0.95f, 0.95f);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
        glVertex2f(-18,-40); glVertex2f(-18,40);
        glVertex2f( 18,-40); glVertex2f( 18,40);
    glEnd();
    glLineWidth(1.0f);
}

void drawRoadMarkings(void)
{
    float lx[2] = { -6.0f, 6.0f };
    float dashLen = 6.0f, period = 9.0f;

    glColor3f(1.0f, 0.90f, 0.0f);
    glPointSize(2.5f);

    for (int lane = 0; lane < 2; lane++) {
        float sy = -40.0f - dashOffset;
        while (sy < 40.0f + period) {
            float y1 = sy, y2 = sy + dashLen;
            if (y1 > 40.0f) break;
            if (y2 < -40.0f) { sy += period; continue; }
            if (y1 < -40.0f) y1 = -40.0f;
            if (y2 > 40.0f)  y2 =  40.0f;
            ddaLine(lx[lane], y1, lx[lane], y2);
            sy += period;
        }
    }

    glPointSize(1.0f);
}

void updateRoadMarkings(void)
{
    dashOffset += 0.40f;
    if (dashOffset >= 9.0f) dashOffset -= 9.0f;
}

void drawOneCloud(float cx, float cy, float sc)
{
    float ox[4]={0,2.5f,-2.5f,0}, oy[4]={0,2.5f,-2.5f,0}, r[4]={2.5f,2,2,2.2f};

    glColor3f(0.98f, 0.98f, 1.0f);
    for (int b = 0; b < 1; b++) {
        glBegin(GL_POLYGON);
        for (int i = 0; i < 10; i++) {
            float a = 2*PI*i/10;
            glVertex2f(cx+ox[b]*sc + r[b]*sc*(float)cos(a),
                       cy+oy[b]*sc + r[b]*sc*(float)sin(a));
        }
        glEnd();
    }
}

void drawClouds(void)
{
    for (int i = 0; i < 4; i++) drawOneCloud(clouds[i].x, clouds[i].y, clouds[i].scale);
}

void updateClouds(void)
{
    for (int i = 0; i < 4; i++) {
        clouds[i].x += clouds[i].speed;
        if (clouds[i].x > 42.0f) clouds[i].x = -42.0f;
    }
}

void drawOneTree(float tx, float ty)
{
    glColor3f(0.36f,0.20f,0.08f);
    glBegin(GL_QUADS);
        glVertex2f(tx-0.6f,ty-4); glVertex2f(tx+0.6f,ty-4);
        glVertex2f(tx+0.6f,ty);   glVertex2f(tx-0.6f,ty);
    glEnd();

    glColor3f(0.10f,0.48f,0.10f);
    glBegin(GL_TRIANGLES);
        glVertex2f(tx-3.5f,ty); glVertex2f(tx+3.5f,ty); glVertex2f(tx,ty+6);
    glEnd();

    glColor3f(0.13f,0.58f,0.13f);
    glBegin(GL_TRIANGLES);
        glVertex2f(tx-2.8f,ty+2.5f); glVertex2f(tx+2.8f,ty+2.5f); glVertex2f(tx,ty+8);
    glEnd();

    glColor3f(0.16f,0.68f,0.16f);
    glBegin(GL_TRIANGLES);
        glVertex2f(tx-2.0f,ty+5); glVertex2f(tx+2.0f,ty+5); glVertex2f(tx,ty+10);
    glEnd();
}

void drawSideTrees(void)
{
    float lx[3]={-22,-28,-32}, rx[3]={22,28,32}, y[3]={-25,5,30};
    for (int i=0;i<3;i++) {
        drawOneTree(lx[i],y[i]);
        drawOneTree(rx[i],y[i]);
    }
}

/* ==============================
   MEMBER 2 - PLAYER CAR
   ============================== */
float playerX = 0.0f, playerY = -28.0f, targetX = 0.0f, playerTilt = 0.0f; // current X, fixed Y, destination X, tilt angle
int   currentLane = 1;   // 0=left, 1=center, 2=right
int   invincibleTimer = 0; // post-collision countdown, car blinks while >0

void filledCircle(float cx, float cy, float r, int seg) // center(cx,cy), radius r, seg boundary points
{
    glBegin(GL_POLYGON); // filled polygon
    for (int i=0;i<seg;i++) { // once per boundary point
        float a=2*PI*i/seg; // angle for this point
        glVertex2f(cx+r*(float)cos(a), cy+r*(float)sin(a)); // boundary point via cos/sin
    }
    glEnd(); // fills enclosed area — solid disk
}

/* Midpoint Circle Algorithm (Member 2) */
void midpointCircleOutline(float cx, float cy, float r) // center(cx,cy), radius r — outline only
{
    int xi=0, yi=(int)r, d=1-(int)r; // start at top of circle, d=decision variable
    float scale = (yi > 0) ? r/yi : 1.0f; // corrects int rounding error back to float radius

    glBegin(GL_POINTS); // plots individual boundary points
    while (xi <= yi) { // one octant only — symmetry handles rest
        float rx=(float)xi*scale, ry=(float)yi*scale; // scale-corrected coordinates
        glVertex2f(cx+rx,cy+ry); // octant 1
        glVertex2f(cx-rx,cy+ry); // octant 2 — flip X
        glVertex2f(cx+rx,cy-ry); // octant 3 — flip Y
        glVertex2f(cx-rx,cy-ry); // octant 4 — flip both
        glVertex2f(cx+ry,cy+rx); // octant 5 — swap X,Y
        glVertex2f(cx-ry,cy+rx); // octant 6 — swap, negate X
        glVertex2f(cx+ry,cy-rx); // octant 7 — swap, negate Y
        glVertex2f(cx-ry,cy-rx); // octant 8 — swap, negate both

        if (d<0) d+=2*xi+3; // inside circle — move right, update d
        else { d+=2*(xi-yi)+5; yi--; } // outside circle — move diagonal, update d
        xi++; // increment every iteration
    }
    glEnd(); // full circle outline done
}

void drawWheel(float wx, float wy) // wheel center(wx,wy)
{
    float r=0.95f; // base radius
    glColor3f(0.08f,0.08f,0.08f); filledCircle(wx,wy,r,32); // black tire — full radius
    glColor3f(0.30f,0.30f,0.35f); glPointSize(1.5f); midpointCircleOutline(wx,wy,r*0.97f); glPointSize(1.0f); // gray rim ring — Midpoint Circle Algorithm at 97% radius
    glColor3f(0.72f,0.72f,0.80f); filledCircle(wx,wy,r*0.55f,20); // silver hub — 55% radius
    glColor3f(0.92f,0.92f,0.96f); filledCircle(wx,wy,r*0.20f,12); // white center cap — 20% radius

    glColor3f(0.60f,0.60f,0.65f); // gray spokes
    glLineWidth(1.5f); // thicker for visibility
    for (int sp=0;sp<5;sp++) { // 5 spokes
        float a=2*PI*sp/5; // 72° apart
        glBegin(GL_LINES);
            glVertex2f(wx,wy); // from center
            glVertex2f(wx+r*0.50f*(float)cos(a),wy+r*0.50f*(float)sin(a)); // to 50% radius
        glEnd();
    }
    glLineWidth(1.0f); // reset
}

void drawPlayerCar(float px, float py) // car center position
{
    if (invincibleTimer > 0 && (invincibleTimer / 5) % 2 == 0) return; // even 5-frame chunk — skip draw, blink effect

    float hw=2.25f, hh=3.50f; // half-width, half-height
    glPushMatrix(); // save state
    glTranslatef(px,py,0); // move origin to car center
    glRotatef(playerTilt,0,0,1); // tilt entire car on Z axis

    glColor3f(0.88f,0.12f,0.12f); // bright red
    glBegin(GL_QUADS);
        glVertex2f(-hw,-hh); glVertex2f(hw,-hh); glVertex2f(hw,hh*0.5f); glVertex2f(-hw,hh*0.5f); // main body — bottom to halfway up
    glEnd();

    glColor3f(0.65f,0.08f,0.08f); // darker red
    glBegin(GL_QUADS);
        glVertex2f(-hw*0.72f,hh*0.5f); glVertex2f(hw*0.72f,hh*0.5f); // roof bottom — 72% wide
        glVertex2f(hw*0.55f,hh); glVertex2f(-hw*0.55f,hh); // roof top — 55% wide, trapezoid shape
    glEnd();

    glColor3f(0.28f,0.52f,0.90f); // blue
    glBegin(GL_QUADS);
        glVertex2f(-hw*0.54f,hh*0.5f); glVertex2f(hw*0.54f,hh*0.5f); // windshield bottom
        glVertex2f(hw*0.40f,hh*0.93f); glVertex2f(-hw*0.40f,hh*0.93f); // windshield top — front glass
    glEnd();

    glColor3f(0.22f,0.45f,0.80f); // darker blue
    glBegin(GL_QUADS);
        glVertex2f(-hw*0.50f,-hh*0.05f); glVertex2f(hw*0.50f,-hh*0.05f); // rear window bottom
        glVertex2f(hw*0.62f,hh*0.44f); glVertex2f(-hw*0.62f,hh*0.44f); // rear window top — angled quad
    glEnd();

    glColor3f(1,1,0.65f); // light yellow
    filledCircle(-hw*0.62f,hh*0.5f,0.42f,16); // left headlight outer
    filledCircle(hw*0.62f,hh*0.5f,0.42f,16); // right headlight outer

    glColor3f(1,1,0.35f); // brighter yellow
    filledCircle(-hw*0.62f,hh*0.5f,0.22f,16); // left headlight inner — glow layer
    filledCircle(hw*0.62f,hh*0.5f,0.22f,16); // right headlight inner — glow layer

    glColor3f(0.95f,0.08f,0.08f); // red
    glBegin(GL_QUADS);
        glVertex2f(-hw,-hh); glVertex2f(-hw*0.6f,-hh); glVertex2f(-hw*0.6f,-hh+0.55f); glVertex2f(-hw,-hh+0.55f); // left tail light
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(hw*0.6f,-hh); glVertex2f(hw,-hh); glVertex2f(hw,-hh+0.55f); glVertex2f(hw*0.6f,-hh+0.55f); // right tail light
    glEnd();

    glColor3f(0.18f,0.18f,0.18f); // dark gray
    glBegin(GL_QUADS);
        glVertex2f(-hw,-hh*0.22f); glVertex2f(hw,-hh*0.22f); glVertex2f(hw,-hh*0.06f); glVertex2f(-hw,-hh*0.06f); // front bumper strip
    glEnd();

    drawWheel(-hw-0.25f, hh*0.12f); // front-left wheel
    drawWheel(hw+0.25f, hh*0.12f);  // front-right wheel
    drawWheel(-hw-0.25f,-hh*0.50f); // rear-left wheel
    drawWheel(hw+0.25f,-hh*0.50f);  // rear-right wheel

    glPopMatrix(); // restore matrix state
}

void initPlayerCar(void)
{
    currentLane=1; // center lane
    playerX=laneX[1]; // current X = center lane
    targetX=laneX[1]; // target X = same, no movement at start
    playerTilt=0; // no tilt
}

void movePlayerLeft(void)
{
    if(currentLane>0){ // not already leftmost
        currentLane--; // move lane index left
        targetX=laneX[currentLane]; // set new destination
        playerTilt= 6.0f; // lean left
    }
}

void movePlayerRight(void)
{
    if(currentLane<2){ // not already rightmost
        currentLane++; // move lane index right
        targetX=laneX[currentLane]; // set new destination
        playerTilt=-6.0f; // lean right
    }
}

void updatePlayerCar(void)
{
    float d=targetX-playerX; // remaining distance to target
    if(d>0.05f||d<-0.05f) playerX+=d*0.18f; // move 18% of remaining distance — smooth deceleration
    else { // close enough
        playerX=targetX; // snap to target
        playerTilt*=0.85f; // decay tilt 15% per frame
        if(playerTilt>-0.1f&&playerTilt<0.1f) playerTilt=0; // snap tilt to zero
    }
}

/* ==============================
   MEMBER 3 - ENEMY CARS
   ============================== */
typedef struct {
    float x,y,speed,r,g,b;
    int lane,active;
} EnemyCar;

EnemyCar enemies[3];

/* Bresenham Line Algorithm (Member 3) */
void bresenhamLine(int x1,int y1,int x2,int y2)
{
    int dx=abs(x2-x1), dy=abs(y2-y1), sx=(x1<x2)?1:-1, sy=(y1<y2)?1:-1, err=dx-dy, e2;
    glBegin(GL_POINTS);
    for(;;){
        glVertex2i(x1,y1);
        if(x1==x2&&y1==y2) break;
        e2=2*err;
        if(e2>-dy){err-=dy;x1+=sx;}
        if(e2<dx){err+=dx;y1+=sy;}
    }
    glEnd();
}

void bresenhamF(float x1,float y1,float x2,float y2)
{
    int S=80;
    bresenhamLine((int)(x1*S),(int)(y1*S),(int)(x2*S),(int)(y2*S));
}

void drawEnemyCar(float ex,float ey,float cr,float cg,float cb)
{
    float hw=2.0f, hh=3.25f;
    glPushMatrix();
    glTranslatef(ex,ey,0);

    glColor3f(cr,cg,cb);
    glBegin(GL_QUADS);
        glVertex2f(-hw,-hh); glVertex2f(hw,-hh); glVertex2f(hw,hh*0.5f); glVertex2f(-hw,hh*0.5f);
    glEnd();

    glColor3f(cr*0.75f,cg*0.75f,cb*0.75f);
    glBegin(GL_QUADS);
        glVertex2f(-hw*0.70f,hh*0.5f); glVertex2f(hw*0.70f,hh*0.5f);
        glVertex2f(hw*0.55f,hh); glVertex2f(-hw*0.55f,hh);
    glEnd();

    glColor3f(0.28f,0.52f,0.90f);
    glBegin(GL_QUADS);
        glVertex2f(-hw*0.52f,hh*0.5f); glVertex2f(hw*0.52f,hh*0.5f);
        glVertex2f(hw*0.40f,hh*0.93f); glVertex2f(-hw*0.40f,hh*0.93f);
    glEnd();

    glColor3f(1,1,0.55f);
    filledCircle(-hw*0.60f,-hh+0.45f,0.38f,16);
    filledCircle(hw*0.60f,-hh+0.45f,0.38f,16);

    glColor3f(0,0,0);
    glPointSize(1.8f);
    bresenhamF(-hw,-hh, hw,-hh);
    bresenhamF(-hw,hh, hw,hh);
    bresenhamF(-hw,-hh,-hw, hh);
    bresenhamF( hw,-hh, hw,hh);
    glPointSize(1.0f);

    glColor3f(0.10f,0.10f,0.10f);
    filledCircle(-hw-0.18f, hh*0.12f,0.82f,20);
    filledCircle(hw+0.18f, hh*0.12f,0.82f,20);
    filledCircle(-hw-0.18f,-hh*0.48f,0.82f,20);
    filledCircle(hw+0.18f,-hh*0.48f,0.82f,20);

    glColor3f(0.65f,0.65f,0.70f);
    filledCircle(-hw-0.18f, hh*0.12f,0.42f,16);
    filledCircle(hw+0.18f, hh*0.12f,0.42f,16);
    filledCircle(-hw-0.18f,-hh*0.48f,0.42f,16);
    filledCircle(hw+0.18f,-hh*0.48f,0.42f,16);

    glPopMatrix();
}

void initEnemyCars(void)
{
    float col[3][3]={{0.15f,0.35f,0.90f},{0.10f,0.72f,0.20f},{0.95f,0.75f,0.10f}};
    for(int i=0;i<3;i++){
        enemies[i].lane=i;
        enemies[i].x=laneX[i];
        enemies[i].y=10.0f+i*22.0f;
        enemies[i].speed=0.30f+i*0.04f;
        enemies[i].r=col[i][0];
        enemies[i].g=col[i][1];
        enemies[i].b=col[i][2];
        enemies[i].active=1;
    }
}

void updateEnemyCars(int lvl)
{
    float base=0.28f+lvl*0.07f;
    for(int i=0;i<3;i++){
        if(!enemies[i].active) continue;
        enemies[i].y-=(enemies[i].speed+base);

        if(enemies[i].y<-50.0f){
            int nl=rand()%3;
            enemies[i].lane=nl;
            enemies[i].x=laneX[nl];
            enemies[i].y=50.0f+(float)(rand()%20);
            enemies[i].speed=0.18f+(float)(rand()%22)/100.0f;
        }
    }
}

void drawAllEnemyCars(void)
{
    for(int i=0;i<3;i++)
        if(enemies[i].active)
            drawEnemyCar(enemies[i].x,enemies[i].y,enemies[i].r,enemies[i].g,enemies[i].b);
}

/* ==============================
   MEMBER 4 - HUD & UI
   ============================== */
void renderText(float x,float y,const char* t,void* font)
{
    glRasterPos2f(x,y);
    for(const char* c=t;*c;c++) glutBitmapCharacter(font,*c);
}

void drawPanel(float bx,float by,float bw,float bh,float r,float g,float b,float a)
{
    glPushMatrix();
    glTranslatef(bx,by,0);
    glScalef(bw,bh,1);
    glColor4f(r,g,b,a);
    glBegin(GL_QUADS);
        glVertex2f(0,0); glVertex2f(1,0); glVertex2f(1,1); glVertex2f(0,1);
    glEnd();
    glPopMatrix();
}

void drawHeart(float hx,float hy,float size)
{
    glPushMatrix();
    glTranslatef(hx,hy,0);
    glScalef(size,size,1);

    glColor3f(1,0.12f,0.12f);
    glBegin(GL_POLYGON);
    for(int i=0;i<=30;i++){
        float a=PI*i/30;
        glVertex2f(-0.5f+0.5f*(float)cos(a),0.5f*(float)sin(a));
    }
    glEnd();

    glBegin(GL_POLYGON);
    for(int i=0;i<=30;i++){
        float a=PI*i/30;
        glVertex2f(0.5f-0.5f*(float)cos(a),0.5f*(float)sin(a));
    }
    glEnd();

    glBegin(GL_TRIANGLES);
        glVertex2f(-1,0); glVertex2f(1,0); glVertex2f(0,-1.2f);
    glEnd();

    glPopMatrix();
}

void drawScore(int sc)
{
    char buf[64];
    drawPanel(-35,33.5f,20,5.5f,0,0,0,0.55f);
    glColor3f(1,1,0);
    sprintf(buf,"SCORE: %06d",sc);
    renderText(-34.2f,35.5f,buf,GLUT_BITMAP_HELVETICA_18);
}

void drawLives(int lv)
{
    drawPanel(17.5f,33.5f,17.5f,5.5f,0,0,0,0.55f);
    glColor3f(1,1,1);
    renderText(18.5f,35.5f,"LIVES:",GLUT_BITMAP_HELVETICA_18);

    for(int i=0;i<lv&&i<3;i++) drawHeart(27.0f+i*3.5f,36.0f,1.2f);
}

void drawLevel(int lvl)
{
    char buf[32];
    drawPanel(-5,33.5f,10,5.5f,0,0,0.22f,0.62f);
    glColor3f(0.4f,1,1);
    sprintf(buf,"LVL %d",lvl);
    renderText(-3.2f,35.5f,buf,GLUT_BITMAP_HELVETICA_18);
}

void drawHighScore(void)
{
    char buf[64];
    drawPanel(-35,28.0f,20,4.5f,0,0,0,0.45f);
    glColor3f(0.7f,1.0f,0.7f);
    sprintf(buf,"BEST: %06d",highScore);
    renderText(-34.2f,29.5f,buf,GLUT_BITMAP_HELVETICA_12);
}

void drawPauseOverlay(void)
{
    glColor4f(0,0,0,0.48f);
    glBegin(GL_QUADS);
        glVertex2f(-35,-40); glVertex2f(35,-40); glVertex2f(35,40); glVertex2f(-35,40);
    glEnd();

    drawPanel(-12,-4.5f,24,9,0.05f,0.05f,0.18f,0.92f);
    glColor3f(1,1,0);
    renderText(-5.5f,2,"PAUSED",GLUT_BITMAP_TIMES_ROMAN_24);
    glColor3f(0.88f,0.88f,0.88f);
    renderText(-10.5f,-2.5f,"Press SPACE to Resume",GLUT_BITMAP_HELVETICA_12);
}

void drawStartScreen(void)
{
    glColor3f(0.04f,0.04f,0.10f);
    glBegin(GL_QUADS);
        glVertex2f(-35,-40); glVertex2f(35,-40); glVertex2f(35,40); glVertex2f(-35,40);
    glEnd();

    glColor3f(0.22f,0.22f,0.25f);
    glBegin(GL_QUADS);
        glVertex2f(-8,-40); glVertex2f(8,-40); glVertex2f(8,10); glVertex2f(-8,10);
    glEnd();

    glColor3f(1,0.9f,0);
    for(int i=-5;i<3;i++){
        glBegin(GL_QUADS);
            glVertex2f(-0.5f,i*10.0f); glVertex2f(0.5f,i*10.0f);
            glVertex2f(0.5f,i*10+5); glVertex2f(-0.5f,i*10+5);
        glEnd();
    }

    drawPanel(-20,10,40,14,0.08f,0.04f,0.28f,0.92f);
    glColor3f(1,0.85f,0);
    renderText(-13.5f,21,"Forza Horizon-99",GLUT_BITMAP_TIMES_ROMAN_24);

    glColor3f(0.80f,0.88f,1);
    renderText(-17.5f,16.5f,"CSE422 Computer Graphics Lab",GLUT_BITMAP_HELVETICA_12);
    renderText(-10.5f,13.5f,"DIU  |  Spring 2026",GLUT_BITMAP_HELVETICA_12);

    drawPanel(-18,-16,36,22,0.05f,0.05f,0.15f,0.88f);
    glColor3f(0.4f,1,1);
    renderText(-6.5f,3.5f,"HOW TO PLAY",GLUT_BITMAP_HELVETICA_18);

    glColor3f(1,1,1);
    renderText(-16.5f,-0.0f,"LEFT / A   :  Move Left",GLUT_BITMAP_HELVETICA_12);
    renderText(-16.5f,-3.0f,"RIGHT / D  :  Move Right",GLUT_BITMAP_HELVETICA_12);
    renderText(-16.5f,-6.0f,"SPACE      :  Pause / Resume",GLUT_BITMAP_HELVETICA_12);
    renderText(-16.5f,-9.0f,"R          :  Restart",GLUT_BITMAP_HELVETICA_12);
    renderText(-16.5f,-12.0f,"ESC        :  Quit",GLUT_BITMAP_HELVETICA_12);

    glColor3f(0.1f,1,0.45f);
    renderText(-14.5f,-24,"Press SPACE to Start!",GLUT_BITMAP_TIMES_ROMAN_24);
}

void drawGameOverScreen(int fs)
{
    char buf[64];
    char buf2[64];

    glColor3f(0.08f,0.02f,0.02f);
    glBegin(GL_QUADS);
        glVertex2f(-35,-40); glVertex2f(35,-40); glVertex2f(35,40); glVertex2f(-35,40);
    glEnd();

    drawPanel(-20,-5,40,24,0.22f,0.02f,0.02f,0.94f);

    glColor3f(1,0.18f,0.18f);
    renderText(-9.5f,13,"GAME  OVER!",GLUT_BITMAP_TIMES_ROMAN_24);

    glColor3f(1,1,0);
    sprintf(buf,"Final Score: %06d",fs);
    renderText(-11.5f,8,buf,GLUT_BITMAP_HELVETICA_18);

    glColor3f(0.7f,1.0f,0.7f);
    sprintf(buf2,"High Score: %06d",highScore);
    renderText(-11.5f,4.5f,buf2,GLUT_BITMAP_HELVETICA_18);

    glColor3f(0.9f,0.9f,0.9f);
    renderText(-13.5f,0,"Press R   to Restart",GLUT_BITMAP_HELVETICA_18);
    renderText(-12,-4.5f,"Press ESC to Quit",GLUT_BITMAP_HELVETICA_12);
}

/* ==============================
   MEMBER 5 - Collision & GAME LOGIC
   ============================== */
typedef struct {
    float x,y,vx,vy,life,r,g,b,sz,angle,rotSpd;
} Particle;

Particle particles[22];
int explosionActive = 0;


/* --- Collision Effect Algorithms --- */
int shockwaveActive = 0;
float shockwaveX = 0.0f, shockwaveY = 0.0f, shockwaveRadius = 0.0f;
int impactTimer = 0;

/*  DDA Line Algorithm for impact rays */
void ddaImpactLine(float x1, float y1, float x2, float y2)
{
    float dx = x2 - x1, dy = y2 - y1;
    float adx = dx < 0 ? -dx : dx;
    float ady = dy < 0 ? -dy : dy;
    int steps = (int)(adx > ady ? adx : ady);
    if (steps == 0) return;

    float xi = dx / steps, yi = dy / steps;
    float x = x1, y = y1;

    glBegin(GL_POINTS);
    for (int i = 0; i <= steps; i++) {
        glVertex2f(x, y);
        x += xi;
        y += yi;
    }
    glEnd();
}

/* Bresenham Line Algorithm for spark streaks */
void bresenhamImpactLine(int x1, int y1, int x2, int y2)
{
    int dx = abs(x2 - x1), dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    glBegin(GL_POINTS);
    while (1) {
        glVertex2i(x1, y1);
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x1 += sx; }
        if (e2 <  dx) { err += dx; y1 += sy; }
    }
    glEnd();
}

void bresenhamImpactLineF(float x1, float y1, float x2, float y2)
{
    int S = 80;
    bresenhamImpactLine((int)(x1*S), (int)(y1*S), (int)(x2*S), (int)(y2*S));
}

/*  Midpoint Circle Algorithm for shockwave ring */
void midpointShockwaveCircle(float cx, float cy, float r)
{
    int x = 0;
    int y = (int)r;
    int d = 1 - (int)r;

    glBegin(GL_POINTS);
    while (x <= y) {
        glVertex2f(cx + x, cy + y);
        glVertex2f(cx - x, cy + y);
        glVertex2f(cx + x, cy - y);
        glVertex2f(cx - x, cy - y);

        glVertex2f(cx + y, cy + x);
        glVertex2f(cx - y, cy + x);
        glVertex2f(cx + y, cy - x);
        glVertex2f(cx - y, cy - x);

        if (d < 0) d += 2*x + 3;
        else {
            d += 2*(x - y) + 5;
            y--;
        }
        x++;
    }
    glEnd();
}

void triggerCollisionEffects(float x, float y)
{
    shockwaveActive = 1;
    shockwaveX = x;
    shockwaveY = y;
    shockwaveRadius = 1.0f;
    impactTimer = 20;
}

void updateCollisionEffects(void)
{
    if (shockwaveActive) {
        shockwaveRadius += 0.6f;
        if (shockwaveRadius > 8.0f) shockwaveActive = 0;
    }

    if (impactTimer > 0) impactTimer--;
}

void drawCollisionEffects(void)
{
    if (shockwaveActive) {
        glColor3f(1.0f, 0.85f, 0.2f);
        glPointSize(2.0f);
        midpointShockwaveCircle(shockwaveX, shockwaveY, shockwaveRadius);
        glPointSize(1.0f);
    }

    if (impactTimer > 0) {
        float len = 5.0f;

        /* DDA impact rays */
        glColor3f(1.0f, 0.2f, 0.2f);
        glPointSize(2.0f);
        ddaImpactLine(shockwaveX, shockwaveY, shockwaveX + len, shockwaveY);
        ddaImpactLine(shockwaveX, shockwaveY, shockwaveX - len, shockwaveY);
        ddaImpactLine(shockwaveX, shockwaveY, shockwaveX, shockwaveY + len);
        ddaImpactLine(shockwaveX, shockwaveY, shockwaveX, shockwaveY - len);

        /* Bresenham spark streaks */
        glColor3f(1.0f, 1.0f, 0.0f);
        bresenhamImpactLineF(shockwaveX, shockwaveY, shockwaveX + 4.0f, shockwaveY + 4.0f);
        bresenhamImpactLineF(shockwaveX, shockwaveY, shockwaveX - 4.0f, shockwaveY + 4.0f);
        bresenhamImpactLineF(shockwaveX, shockwaveY, shockwaveX + 4.0f, shockwaveY - 4.0f);
        bresenhamImpactLineF(shockwaveX, shockwaveY, shockwaveX - 4.0f, shockwaveY - 4.0f);
        glPointSize(1.0f);
    }
}

void spawnExplosion(float ex,float ey)
{
    explosionActive=1;
    for(int i=0;i<22;i++){
        float a=2*PI*(float)rand()/(float)RAND_MAX;
        float sp=1.0f+(float)(rand()%40)/100.0f;

        particles[i].x=ex;
        particles[i].y=ey;
        particles[i].vx=sp*(float)cos(a);
        particles[i].vy=sp*(float)sin(a);
        particles[i].life=1.0f;
        particles[i].r=1;
        particles[i].g=0.25f+(float)(rand()%55)/100.0f;
        particles[i].b=0;
        particles[i].sz=0.45f+(float)(rand()%30)/100.0f;
        particles[i].angle=(float)(rand()%360);
        particles[i].rotSpd=5+(float)(rand()%14);
    }
}

void updateExplosion(void)
{
    if(!explosionActive) return;

    int any=0;
    for(int i=0;i<22;i++){
        if(particles[i].life<=0) continue;
        any=1;
        particles[i].x+=particles[i].vx;
        particles[i].y+=particles[i].vy;
        particles[i].vy-=0.012f;
        particles[i].life-=0.025f;
        particles[i].angle+=particles[i].rotSpd;
    }

    if(!any) explosionActive=0;
}

void drawExplosion(void)
{
    if(!explosionActive) return;

    for(int i=0;i<22;i++){
        float lf=particles[i].life;
        if(lf<=0) continue;

        glColor3f(particles[i].r*lf, particles[i].g*lf*0.7f, 0);

        glPushMatrix();
        glTranslatef(particles[i].x,particles[i].y,0);
        glRotatef(particles[i].angle,0,0,1);
        glScalef(particles[i].sz*lf,particles[i].sz*lf,1);

        glBegin(GL_QUADS);
            glVertex2f(-0.5f,-0.5f); glVertex2f(0.5f,-0.5f);
            glVertex2f(0.5f,0.5f);   glVertex2f(-0.5f,0.5f);
        glEnd();

        glPopMatrix();
    }
}

/* AABB Collision Detection */
int aabbCollide(float ax,float ay,float ahw,float ahh,float bx,float by,float bhw,float bhh)
{
    float dx=ax-bx; if(dx<0)dx=-dx;
    float dy=ay-by; if(dy<0)dy=-dy;
    return (dx<ahw+bhw)&&(dy<ahh+bhh);
}

void checkCollisions(void)
{
    if(invincibleTimer>0){
        invincibleTimer--;
        return;
    }

    for(int i=0;i<3;i++){
        if(!enemies[i].active) continue;

        if(aabbCollide(playerX,playerY,2.0f,3.2f, enemies[i].x,enemies[i].y,1.85f,3.0f)){
            lives--;
            spawnExplosion(playerX,playerY);
            triggerCollisionEffects(playerX, playerY);
            enemies[i].y=55.0f;

            if(lives<=0){
                lives=0;
                if(score > highScore) highScore = score;
                gameState=STATE_OVER;
                return;
            }

            invincibleTimer=100;
        }
    }
}

void initGame(void)
{
    score=0;
    lives=3;
    level=1;
    frameCount=0;
    invincibleTimer=0;
    explosionActive=0;
    shockwaveActive=0;
    impactTimer=0;

    for(int i=0;i<22;i++) particles[i].life=0;

    initPlayerCar();
    initEnemyCars();
    initBackground();
}

/* ==============================
   MAIN DISPLAY
   ============================== */
void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    if(gameState==STATE_START) {
        drawStartScreen();
    }
    else if(gameState==STATE_PLAY || gameState==STATE_PAUSE) {
        drawSky();
        drawRoad();
        drawRoadMarkings();
        drawSideTrees();
        drawClouds();

        drawAllEnemyCars();
        drawPlayerCar(playerX,playerY);
        drawExplosion();
        drawCollisionEffects();

        drawScore(score);
        drawLives(lives);
        drawLevel(level);
        drawHighScore();

        if(gameState==STATE_PAUSE) drawPauseOverlay();
    }
    else if(gameState==STATE_OVER) {
        drawGameOverScreen(score);
    }

    glutSwapBuffers();
}

/* ==============================
   TIMER
   ============================== */
void timerFunc(int v)
{
    if(gameState==STATE_PLAY){
        updateRoadMarkings();
        updateClouds();
        updatePlayerCar();
        updateEnemyCars(level);
        updateExplosion();
        updateCollisionEffects();
        checkCollisions();

        frameCount++;
        if(frameCount % 3 == 0) score++;

        if(score > highScore) highScore = score;
        if(score > 0 && score % 300 == 0 && level < 5) level++;
    }

    glutPostRedisplay();
    glutTimerFunc(16,timerFunc,0);
}

/* ==============================
   INPUT
   ============================== */
void keyboard(unsigned char key,int x,int y)
{
    switch(key){
    case 'a': case 'A':
        if(gameState==STATE_PLAY) movePlayerLeft();
        break;

    case 'd': case 'D':
        if(gameState==STATE_PLAY) movePlayerRight();
        break;

    case ' ':
        if(gameState==STATE_PLAY) gameState=STATE_PAUSE;
        else if(gameState==STATE_PAUSE) gameState=STATE_PLAY;
        else if(gameState==STATE_START){
            initGame();
            gameState=STATE_PLAY;
        }
        break;

    case 'r': case 'R':
        if(gameState==STATE_OVER){
            initGame();
            gameState=STATE_PLAY;
        }
        break;

    case 27:
        exit(0);
    }
}

void specialKeys(int key,int x,int y)
{
    if(gameState!=STATE_PLAY) return;

    if(key==GLUT_KEY_LEFT)  movePlayerLeft();
    if(key==GLUT_KEY_RIGHT) movePlayerRight();
}

void reshape(int w,int h)
{
    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-35,35,-40,40,-1,1);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

/* ==============================
   MAIN
   ============================== */
int main(int argc,char** argv)
{
    srand((unsigned int)time(NULL));

    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB);
    glutInitWindowSize(700,800);
    glutInitWindowPosition(150,50);
    glutCreateWindow("Forza Horizon-99 | CSE422 | DIU");

    glClearColor(0.0f,0.0f,0.0f,1.0f);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-35,35,-40,40,-1,1);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    initBackground();
    initPlayerCar();
    initEnemyCars();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutTimerFunc(16,timerFunc,0);

    glutMainLoop();
    return 0;
}

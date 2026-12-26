#include <windows.h>  // for MS Windows
#include <GL/glut.h>  // GLUT, include glu.h and gl.h
#include <stdlib.h>
#include <math.h>

#define MAX_DROPS 1000

bool isNight = false;

float position = 0.0f;
float speed = 0.05f;
float boatPosition = 0.0f;
float boatSpeed = 0.03f;
float cloudPosition = 0.0f;
float cloudSpeed = 0.01f;

float leafOffset = 0.0f;

void circle(float radius, float xc, float yc, float r, float g, float b)
{
    glBegin(GL_POLYGON);
	for(int i=0;i<200;i++)
        {
            glColor3ub(r,g,b);
            float pi=3.1416;
            float A=(i*2*pi)/200;
            float r=radius;
            float x = r * cos(A);
            float y = r * sin(A);
            glVertex2f(x+xc,y+yc);
        }
	glEnd();
}

// Rain variables
float dropX[MAX_DROPS];
float dropY[MAX_DROPS];
int totalDrops = 0;
bool isRaining = false;

// Function to add a new raindrop
void addDrop() {
    if (totalDrops < MAX_DROPS) {
        dropX[totalDrops] = -2.0f + static_cast<float>(rand()) / (RAND_MAX / 4.0f);
        dropY[totalDrops] = 2.0f;
        totalDrops++;
    }
}

// Function to draw the raindrops
void drawRaindrops() {
    glLineWidth(1.5f);
    glColor3f(0.4f, 0.7f, 1.0f);
    glBegin(GL_LINES);
    for (int i = 0; i < totalDrops; i++) {
        glVertex2f(dropX[i], dropY[i]);
        glVertex2f(dropX[i], dropY[i] - 0.08f);
    }
    glEnd();
}

void drawBuilding(int r, int g, int b) {
	glBegin(GL_QUADS);

	// Building body
	glColor3ub(r, g, b);
	glVertex2f(0.1f, 0.0f);
	glVertex2f(0.6f, 0.0f);
	glVertex2f(0.6f, 0.7f);
	glVertex2f(0.1f, 0.7f);

	// Roof 1
	glColor3ub(167, 139, 125);
	glVertex2f(0.1f, 0.7f);
	glVertex2f(0.6f, 0.7f);
	glVertex2f(0.64f, 0.74f);
	glVertex2f(0.06f, 0.74f);

	// Roof 2
	glColor3ub(219, 181, 162);
	glVertex2f(0.06f, 0.74f);
	glVertex2f(0.64f, 0.74f);
	glVertex2f(0.64f, 0.78f);
	glVertex2f(0.06f, 0.78f);

	// Mid block
	glColor3ub(219, 181, 162);
	glVertex2f(0.08f, 0.28f);
	glVertex2f(0.62f, 0.28f);
	glVertex2f(0.62f, 0.24f);
	glVertex2f(0.08f, 0.24f);

	// Windows color
    if (isNight) {
        glColor3ub(255, 225, 80); // Yellowish at night
    } else {
        glColor3ub(12, 162, 187);
    }

	// Window 1
	glVertex2f(0.12f, 0.66f);
	glVertex2f(0.2f, 0.66f);
	glVertex2f(0.2f, 0.54f);
	glVertex2f(0.12f, 0.54f);

	// Window 2
	glVertex2f(0.3f, 0.66f);
	glVertex2f(0.38f, 0.66f);
	glVertex2f(0.38f, 0.54f);
	glVertex2f(0.3f, 0.54f);

	// Window 3
	glVertex2f(0.5f, 0.66f);
	glVertex2f(0.58f, 0.66f);
	glVertex2f(0.58f, 0.54f);
	glVertex2f(0.5f, 0.54f);

	// Window 4
	glVertex2f(0.12f, 0.46f);
	glVertex2f(0.2f, 0.46f);
	glVertex2f(0.2f, 0.34f);
	glVertex2f(0.12f, 0.34f);

	// Window 5
	glVertex2f(0.3f, 0.46f);
	glVertex2f(0.38f, 0.46f);
	glVertex2f(0.38f, 0.34f);
	glVertex2f(0.3f, 0.34f);

	// Window 6
	glVertex2f(0.5f, 0.46f);
	glVertex2f(0.58f, 0.46f);
	glVertex2f(0.58f, 0.34f);
	glVertex2f(0.5f, 0.34f);

	// Window 7
	glVertex2f(0.12f, 0.18f);
	glVertex2f(0.2f, 0.18f);
	glVertex2f(0.2f, 0.06f);
	glVertex2f(0.12f, 0.06f);

	// Window 8
	glVertex2f(0.5f, 0.18f);
	glVertex2f(0.58f, 0.18f);
	glVertex2f(0.58f, 0.06f);
	glVertex2f(0.5f, 0.06f);

	// Main Gate
	glColor3ub(12, 162, 187);
	glVertex2f(0.26f, 0.2f);
	glVertex2f(0.44f, 0.2f);
	glVertex2f(0.44f, 0.0f);
	glVertex2f(0.26f, 0.0f);

	glEnd();
}


void drawCar(int r, int g, int b) {
	// Lower Body
	glBegin(GL_QUADS);
	glColor3ub(r, g, b);
	glVertex2f(-0.60f, -0.32f);
	glVertex2f( 0.00f, -0.32f);
	glVertex2f( 0.00f, -0.44f);
	glVertex2f(-0.60f, -0.44f);
	glEnd();

	// Upper Cabin
	glBegin(GL_QUADS);
	glColor3ub(180, 225, 245);
	glVertex2f(-0.53f, -0.32f);
	glVertex2f(-0.48f, -0.20f);
	glVertex2f(-0.16f, -0.20f);
	glVertex2f(-0.08f, -0.32f);
	glEnd();

	// Outlines
	glLineWidth(2.5f);
	glColor3ub(30, 30, 30);

	glBegin(GL_LINE_LOOP);
	glVertex2f(-0.53f, -0.32f);
	glVertex2f(-0.48f, -0.20f);
	glVertex2f(-0.16f, -0.20f);
	glVertex2f(-0.08f, -0.32f);
	glEnd();

	// Window pillars
	glBegin(GL_LINES);
	glVertex2f(-0.40f, -0.20f);
	glVertex2f(-0.40f, -0.32f);

	glVertex2f(-0.23f, -0.20f);
	glVertex2f(-0.23f, -0.32f);
	glEnd();

	// Lower body outline
	glBegin(GL_LINE_LOOP);
	glVertex2f(-0.60f, -0.32f);
	glVertex2f( 0.00f, -0.32f);
	glVertex2f( 0.00f, -0.44f);
	glVertex2f(-0.60f, -0.44f);
	glEnd();

	// Wheels
	circle(0.075f, -0.49f, -0.45f, 35, 35, 35);
	circle(0.075f, -0.11f, -0.45f, 35, 35, 35);

	// Inner wheel
	circle(0.035f, -0.49f, -0.45f, 200, 200, 200);
	circle(0.035f, -0.11f, -0.45f, 200, 200, 200);
}

void drawBus(int r, int g, int b) {
	// Main Body
	glBegin(GL_QUADS);
	glColor3ub(r, g, b);
	glVertex2f(-1.80f, -0.16f);
	glVertex2f(-1.00f, -0.16f);
	glVertex2f(-1.00f, -0.40f);
	glVertex2f(-1.80f, -0.40f);
	glEnd();

	// Lower Accent Trim
	glBegin(GL_QUADS);
	glColor3ub(245, 245, 245);
	glVertex2f(-1.80f, -0.32f);
	glVertex2f(-1.00f, -0.32f);
	glVertex2f(-1.00f, -0.40f);
	glVertex2f(-1.80f, -0.40f);
	glEnd();

	// Windows
	glBegin(GL_QUADS);
	glColor3ub(180, 225, 245);

	// Window 1
	glVertex2f(-1.74f, -0.18f);
	glVertex2f(-1.66f, -0.18f);
	glVertex2f(-1.66f, -0.24f);
	glVertex2f(-1.74f, -0.24f);

	// Window 2
	glVertex2f(-1.56f, -0.18f);
	glVertex2f(-1.48f, -0.18f);
	glVertex2f(-1.48f, -0.24f);
	glVertex2f(-1.56f, -0.24f);

	// Window 3
	glVertex2f(-1.39f, -0.18f);
	glVertex2f(-1.31f, -0.18f);
	glVertex2f(-1.31f, -0.24f);
	glVertex2f(-1.39f, -0.24f);

	// Window 4
	glVertex2f(-1.24f, -0.18f);
	glVertex2f(-1.16f, -0.18f);
	glVertex2f(-1.16f, -0.24f);
	glVertex2f(-1.24f, -0.24f);

	// Front Windshield
	glVertex2f(-1.10f, -0.16f);
	glVertex2f(-1.00f, -0.16f);
	glVertex2f(-1.00f, -0.24f);
	glVertex2f(-1.10f, -0.24f);
	glEnd();

	// Outlines
	glLineWidth(2.5f);
	glColor3ub(30, 30, 30);

	glBegin(GL_LINE_LOOP);
	glVertex2f(-1.80f, -0.16f);
	glVertex2f(-1.00f, -0.16f);
	glVertex2f(-1.00f, -0.40f);
	glVertex2f(-1.80f, -0.40f);
	glEnd();

	// Horizontal belt line
	glBegin(GL_LINES);
	glVertex2f(-1.80f, -0.32f);
	glVertex2f(-1.00f, -0.32f);
	glEnd();

	// Window 1 outline
	glBegin(GL_LINE_LOOP);
	glVertex2f(-1.74f, -0.18f);
	glVertex2f(-1.66f, -0.18f);
	glVertex2f(-1.66f, -0.24f);
	glVertex2f(-1.74f, -0.24f);
	glEnd();

	// Window 2 outline
	glBegin(GL_LINE_LOOP);
	glVertex2f(-1.56f, -0.18f);
	glVertex2f(-1.48f, -0.18f);
	glVertex2f(-1.48f, -0.24f);
	glVertex2f(-1.56f, -0.24f);
	glEnd();

	// Window 3 outline
	glBegin(GL_LINE_LOOP);
	glVertex2f(-1.39f, -0.18f);
	glVertex2f(-1.31f, -0.18f);
	glVertex2f(-1.31f, -0.24f);
	glVertex2f(-1.39f, -0.24f);
	glEnd();

	// Window 4 outline
	glBegin(GL_LINE_LOOP);
	glVertex2f(-1.24f, -0.18f);
	glVertex2f(-1.16f, -0.18f);
	glVertex2f(-1.16f, -0.24f);
	glVertex2f(-1.24f, -0.24f);
	glEnd();

	// Windshield outline
	glBegin(GL_LINE_LOOP);
	glVertex2f(-1.10f, -0.16f);
	glVertex2f(-1.00f, -0.16f);
	glVertex2f(-1.00f, -0.24f);
	glVertex2f(-1.10f, -0.24f);
	glEnd();


	// Outer tires
	circle(0.080f, -1.69f, -0.43f, 35, 35, 35);
	circle(0.090f, -1.13f, -0.43f, 35, 35, 35);

	// Inner wheel rims
	circle(0.038f, -1.69f, -0.43f, 200, 200, 200);
	circle(0.042f, -1.13f, -0.43f, 200, 200, 200);
}

void drawBoat(int r, int g, int b) {

	glBegin(GL_QUADS);
	glColor3ub(r, g, b); // Custom hull color
	glVertex2f(-0.30f, -1.73f);
	glVertex2f( 0.49f, -1.73f);
	glVertex2f( 0.41f, -1.88f);
	glVertex2f(-0.18f, -1.88f);
	glEnd();

	// Main Cabin
	glBegin(GL_QUADS);
	glColor3ub(245, 245, 245);
	glVertex2f(-0.18f, -1.60f);
	glVertex2f( 0.41f, -1.60f);
	glVertex2f( 0.41f, -1.73f);
	glVertex2f(-0.18f, -1.73f);
	glEnd();

	// Funnel
	glBegin(GL_QUADS);
	glColor3ub(220, 50, 50);
	glVertex2f(0.17f, -1.52f);
	glVertex2f(0.24f, -1.52f);
	glVertex2f(0.24f, -1.60f);
	glVertex2f(0.17f, -1.60f);
	glEnd();

	// Outlines
	glLineWidth(2.5f);
	glColor3ub(30, 30, 30);

	// Hull outline
	glBegin(GL_LINE_LOOP);
	glVertex2f(-0.30f, -1.73f);
	glVertex2f( 0.49f, -1.73f);
	glVertex2f( 0.41f, -1.88f);
	glVertex2f(-0.18f, -1.88f);
	glEnd();

	// Cabin outline
	glBegin(GL_LINE_LOOP);
	glVertex2f(-0.18f, -1.60f);
	glVertex2f( 0.41f, -1.60f);
	glVertex2f( 0.41f, -1.73f);
	glVertex2f(-0.18f, -1.73f);
	glEnd();

	// Smokestack outline
	glBegin(GL_LINE_LOOP);
	glVertex2f(0.17f, -1.52f);
	glVertex2f(0.24f, -1.52f);
	glVertex2f(0.24f, -1.60f);
	glVertex2f(0.17f, -1.60f);
	glEnd();
}


void drawCloud() {
	circle(0.20f, -0.72f, 1.56f, 255, 255, 255);
	circle(0.12f, -0.60f, 1.70f, 255, 255, 255);
	circle(0.15f, -0.40f, 1.52f, 255, 255, 255);
}

void drawSun() {
	circle(0.25f, 0.16f, 1.61f, 255, 215, 0);
}

void drawMoon() {
	circle(0.25f, 0.16f, 1.61f, 246, 241, 213);
}

void drawLamppost(int r, int g, int b) {
	// Vertical Pole
	glBegin(GL_QUADS);
	glColor3ub(45, 45, 45);
	glVertex2f(-0.136f, 0.700f);
	glVertex2f(-0.100f, 0.700f);
	glVertex2f(-0.104f, 0.153f);
	glVertex2f(-0.138f, 0.153f);
	glEnd();

	// Left Lamp Head
	glBegin(GL_POLYGON);
	glColor3ub(r, g, b);
	glVertex2f(-0.270f, 0.688f);
	glVertex2f(-0.233f, 0.703f);
	glVertex2f(-0.173f, 0.703f);
	glVertex2f(-0.195f, 0.671f);
	glVertex2f(-0.251f, 0.672f);
	glEnd();

	// Right Lamp Head
	glBegin(GL_POLYGON);
	glColor3ub(r, g, b);
	glVertex2f(-0.054f, 0.703f);
	glVertex2f(-0.004f, 0.702f);
	glVertex2f( 0.025f, 0.682f);
	glVertex2f(-0.004f, 0.662f);
	glVertex2f(-0.060f, 0.662f);
	glEnd();

	// Outlines
	glLineWidth(2.5f);
	glColor3ub(30, 30, 30);

	// Pole outline
	glBegin(GL_LINE_LOOP);
	glVertex2f(-0.136f, 0.700f);
	glVertex2f(-0.100f, 0.700f);
	glVertex2f(-0.104f, 0.153f);
	glVertex2f(-0.138f, 0.153f);
	glEnd();


	glBegin(GL_LINES);
	glVertex2f(-0.233f, 0.703f);
	glVertex2f(-0.004f, 0.702f);
	glEnd();

	// Left lamp outline
	glBegin(GL_LINE_LOOP);
	glVertex2f(-0.270f, 0.688f);
	glVertex2f(-0.233f, 0.703f);
	glVertex2f(-0.173f, 0.703f);
	glVertex2f(-0.195f, 0.671f);
	glVertex2f(-0.251f, 0.672f);
	glEnd();

	// Right lamp outline
	glBegin(GL_LINE_LOOP);
	glVertex2f(-0.054f, 0.703f);
	glVertex2f(-0.004f, 0.702f);
	glVertex2f( 0.025f, 0.682f);
	glVertex2f(-0.004f, 0.662f);
	glVertex2f(-0.060f, 0.662f);
	glEnd();
}


void drawTree() {
	// Tree Trunk
	glBegin(GL_QUADS);
	glColor3ub(115, 70, 35);
	glVertex2f(-0.278f, 0.456f);
	glVertex2f(-0.252f, 0.456f);
	glVertex2f(-0.248f, 0.200f);
	glVertex2f(-0.274f, 0.200f);
	glEnd();

	// outline
	glLineWidth(2.0f);
	glColor3ub(40, 25, 15);
	glBegin(GL_LINE_LOOP);
	glVertex2f(-0.278f, 0.456f);
	glVertex2f(-0.252f, 0.456f);
	glVertex2f(-0.248f, 0.200f);
	glVertex2f(-0.274f, 0.200f);
	glEnd();

	// Tree Leaf
	circle(0.075f, -0.276f + leafOffset, 0.500f, 34, 139, 34);
}

void building1() //B1
{
    // Building 1 (Far Left)
	glPushMatrix();
	glTranslatef(-1.85f, 0.2f, 0.0f);
	drawBuilding(220, 255, 168);
	glPopMatrix();
}

void building2() //B2
{
    // Building 2 (Center-Left)
	glPushMatrix();
	glTranslatef(-0.85f, 0.2f, 0.0f);
	drawBuilding(240, 100, 0);
	glPopMatrix();
}

void building3() //B3
{
    // Building 3 (Center-Right)
	glPushMatrix();
	glTranslatef(0.15f, 0.2f, 0.0f);
	drawBuilding(0, 100, 230);
	glPopMatrix();
}

void building4() //B4
{
    // Building 4 (Far Right)
	glPushMatrix();
	glTranslatef(1.15f, 0.2f, 0.0f);
	drawBuilding(244, 190, 188);
	glPopMatrix();
}

void car1() //C1
{
    // Top-Middle Car
	glPushMatrix();
	glTranslatef(-0.30f - position, 0.0f, 0.0f);
	glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
	glTranslatef(0.30f, 0.0f, 0.0f);
	drawCar(220, 40, 40);     // Red
	glPopMatrix();
}

void car2() //C2
{
    // Top-Right Car
	glPushMatrix();
	glTranslatef(1.10f - position, 0.04f, 0.0f);
	glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
	glTranslatef(0.30f, 0.0f, 0.0f);
	drawCar(30, 144, 255);    // Blue
	glPopMatrix();
}

void car3() //C3
{
    // Bottom-Left Car
	glPushMatrix();
	glTranslatef(-1.20f + position, -0.56f, 0.0f);
	drawCar(245, 195, 20);    // Yellow
	glPopMatrix();
}

void car4() //C4
{
    // Bottom-Right Car
	glPushMatrix();
	glTranslatef(1.60f + position, -0.56f, 0.0f);
	drawCar(46, 204, 113);    // Green
	glPopMatrix();
}

void bus1() //Bs1
{
    // Top-Left Bus
	glPushMatrix();
	glTranslatef(-1.40f - position, 0.0f, 0.0f);
	glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
	glTranslatef(1.40f, 0.0f, 0.0f);
	drawBus(255, 140, 0);     // Orange Bus
	glPopMatrix();
}

void bus2() //Bs2
{
    // Bottom-Middle Bus
	glPushMatrix();
	glTranslatef(1.20f + position, -0.60f, 0.0f);
	drawBus(65, 105, 225);    // Blue Bus
	glPopMatrix();
}

void boat1() //Bt1
{
    // Left Boat
	glPushMatrix();
	glTranslatef(-1.205f + boatPosition, 0.0f, 0.0f);
	glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
	glTranslatef(-0.095f, 0.0f, 0.0f);
	drawBoat(180, 45, 45);    // Crimson
	glPopMatrix();
}

void boat2() //Bt2
{
    // Middle Boat
	glPushMatrix();
	glTranslatef(0.0f - boatPosition, 0.0f, 0.0f);
	drawBoat(139, 69, 19);    // Saddle Brown
	glPopMatrix();
}

void boat3() //Bt3
{
    // Right Boat
	glPushMatrix();
	glTranslatef(1.30f - boatPosition, 0.0f, 0.0f);
	drawBoat(30, 100, 160);   // Navy Blue
	glPopMatrix();
}

void lamppost1() //L1
{
    // Left Lamppost
	glPushMatrix();
	glTranslatef(-0.774f, -0.010f, 0.0f);
	if (isNight) {
        drawLamppost(255, 225, 70);
    } else {
        drawLamppost(255, 235, 255);
    }
	glPopMatrix();
}

void lamppost2() //L2
{
    // Middle Lamppost
	glPushMatrix();
	glTranslatef(0.2f, 0.0f, 0.0f);
	if (isNight) {
        drawLamppost(255, 225, 70);
    } else {
        drawLamppost(255, 235, 255);
    }
	glPopMatrix();
}

void lamppost3() //L3
{
    // Right Lamppost
	glPushMatrix();
	glTranslatef(1.192f, -0.028f, 0.0f);
	if (isNight) {
        drawLamppost(255, 225, 70);
    } else {
        drawLamppost(255, 235, 255);
    }
	glPopMatrix();
}

void tree1() //T1
{
    // Left Tree
	glPushMatrix();
	glTranslatef(-0.844f, 0.0f, 0.0f);
	drawTree();
	glPopMatrix();
}

void tree2() //T2
{
    // Middle Tree
	glPushMatrix();
	glTranslatef(0.15f, 0.0f, 0.0f);
	drawTree();
	glPopMatrix();
}

void tree3() //T3
{
    // Right Tree
	glPushMatrix();
	glTranslatef(1.156f, 0.0f, 0.0f);
	drawTree();
	glPopMatrix();
}

void cloud1() //Cd1
{
    // Left Cloud
	glPushMatrix();
	glTranslatef(-0.96f + cloudPosition, 0.08f, 0.0f);
	drawCloud();
	glPopMatrix();
}

void cloud2() //Cd2
{
    // Center-Left Cloud
	glPushMatrix();
	glTranslatef(0.0f + cloudPosition, 0.0f, 0.0f);
	drawCloud();
	glPopMatrix();
}

void cloud3() //Cd3
{
    // Center-Right Cloud
	glPushMatrix();
	glTranslatef(1.52f + cloudPosition, 0.04f, 0.0f);
	drawCloud();
	glPopMatrix();
}

void cloud4() //Cd4
{
    // Right Cloud
	glPushMatrix();
	glTranslatef(2.26f + cloudPosition, 0.10f, 0.0f);
	drawCloud();
	glPopMatrix();
}

void sun1() //Sn1
{
	glPushMatrix();
	glTranslatef(0.0f, 0.0f, 0.0f);
	drawSun();
	glPopMatrix();
}

void moon1() //Mn1
{
	glPushMatrix();
	glTranslatef(0.0f, 0.0f, 0.0f);
	drawMoon();
	glPopMatrix();
}

void road1() //Rd1
{
    //roads
	glBegin(GL_QUADS);
	glColor3ub(84,81,81);
	glVertex2f(-2.0f, -1.2f);
	glVertex2f(2.0f, -1.2f);
	glVertex2f(2.0f, 0.0f);
	glVertex2f(-2.0f, 0.0f);

	//ground
	glColor3ub(103,65,7);
	glVertex2f(-2.0f, 0.2f);
	glVertex2f(2.0f, 0.2f);
	glVertex2f(2.0f, 0.0f);
	glVertex2f(-2.0f, 0.0f);
	glEnd();

	glBegin(GL_LINES);
	glLineWidth(6.5f);
	glColor3ub(255,255,255);
	glVertex2f(-2.0f, -0.6f);
	glVertex2f(2.0f, -0.6f);
	glEnd();


}

void river1() //R1
{
    glBegin(GL_QUADS);
    //River
	glColor3ub(14, 135, 204);
	glVertex2f(-2.0f, -1.2f);
	glVertex2f(-2.0f, -2.0f);
	glVertex2f(2.0f, -2.0f);
	glVertex2f(2.0f, -1.2f);
	glEnd();

	//Sands
	glBegin(GL_POLYGON);
	glColor3ub(194, 178, 128);
	glVertex2f(-2.00f, -1.20f);
	glVertex2f( 2.00f, -1.20f);
	glVertex2f( 2.00f, -1.25f);
	glVertex2f( 1.92f, -1.23f);
	glVertex2f( 1.74f, -1.24f);
	glVertex2f( 1.60f, -1.28f);
	glVertex2f( 1.36f, -1.25f);
	glVertex2f( 1.14f, -1.27f);
	glVertex2f( 1.04f, -1.27f);
	glVertex2f( 0.76f, -1.25f);
	glVertex2f( 0.54f, -1.24f);
	glVertex2f( 0.48f, -1.24f);
	glVertex2f( 0.32f, -1.28f);
	glVertex2f( 0.08f, -1.25f);
	glVertex2f(-0.08f, -1.26f);
	glVertex2f(-0.26f, -1.24f);
	glVertex2f(-0.44f, -1.26f);
	glVertex2f(-0.62f, -1.29f);
	glVertex2f(-0.82f, -1.30f);
	glVertex2f(-0.98f, -1.25f);
	glVertex2f(-1.26f, -1.26f);
	glVertex2f(-1.46f, -1.24f);
	glVertex2f(-1.66f, -1.26f);
	glVertex2f(-1.73f, -1.25f);
	glVertex2f(-1.86f, -1.29f);
	glVertex2f(-2.00f, -1.28f);
    glEnd();
}

void sky1() //S1
{
    glBegin(GL_QUADS);

    if(isNight)
    {
        glColor3ub(10, 15, 45);
    }
	else{
        glColor3ub(135, 206, 235);
	}
	glVertex2f(-2.0f, 0.2f);
	glVertex2f(2.0f, 0.2f);
	glVertex2f(2.0f, 2.0f);
	glVertex2f(-2.0f, 2.0f);
	glEnd();
}

void bush1() //Bh1
{
    //Bushes
   glBegin(GL_POLYGON);
	glColor3ub(34, 139, 34);
	glVertex2f(-2.00f, 0.20f);
	glVertex2f( 2.00f, 0.20f);
	glVertex2f( 2.00f, 0.28f);
	glVertex2f( 1.90f, 0.30f);
	glVertex2f( 1.80f, 0.30f);
	glVertex2f( 1.69f, 0.27f);
	glVertex2f( 1.57f, 0.29f);
	glVertex2f( 1.44f, 0.30f);
	glVertex2f( 1.34f, 0.29f);
	glVertex2f( 1.25f, 0.27f);
	glVertex2f( 1.16f, 0.28f);
	glVertex2f( 1.04f, 0.28f);
	glVertex2f( 0.93f, 0.29f);
	glVertex2f( 0.90f, 0.29f);
	glVertex2f( 0.75f, 0.31f);
	glVertex2f( 0.63f, 0.28f);
	glVertex2f( 0.53f, 0.28f);
	glVertex2f( 0.41f, 0.29f);
	glVertex2f( 0.35f, 0.30f);
	glVertex2f( 0.26f, 0.29f);
	glVertex2f( 0.15f, 0.28f);
	glVertex2f( 0.04f, 0.28f);
	glVertex2f(-0.09f, 0.30f);
	glVertex2f(-0.16f, 0.29f);
	glVertex2f(-0.22f, 0.27f);
	glVertex2f(-0.25f, 0.27f);
	glVertex2f(-0.29f, 0.28f);
	glVertex2f(-0.35f, 0.30f);
	glVertex2f(-0.47f, 0.33f);
	glVertex2f(-0.58f, 0.32f);
	glVertex2f(-0.66f, 0.28f);
	glVertex2f(-0.79f, 0.31f);
	glVertex2f(-0.82f, 0.31f);
	glVertex2f(-0.90f, 0.30f);
	glVertex2f(-1.00f, 0.27f);
	glVertex2f(-1.10f, 0.30f);
	glVertex2f(-1.20f, 0.30f);
	glVertex2f(-1.31f, 0.28f);
	glVertex2f(-1.40f, 0.30f);
	glVertex2f(-1.56f, 0.28f);
	glVertex2f(-1.70f, 0.28f);
	glVertex2f(-1.83f, 0.29f);
	glVertex2f(-1.92f, 0.29f);
	glVertex2f(-2.00f, 0.26f);
	glEnd();

}

void dayscene()
{
	road1();
	river1();
	sky1();
	bush1();


	//Buildings
	building1();
	building2();
	building3();
	building4();

	//Cars
	car1();
	car2();
	car3();
	car4();

	//Buses
    bus1();
    bus2();


    //Boats
    boat1();
    boat2();
    boat3();


    //Lampposts
    lamppost1();
    lamppost2();
    lamppost3();


    //Tress
    tree1();
    tree2();
    tree3();

    //Sun
    sun1();

    //Clouds
    cloud1();
    cloud2();
    cloud3();
    cloud4();

    if (isRaining) {
        drawRaindrops();
    }
}

void nightscene()
{
    sky1();

    // Stars
    glPointSize(2.5f);
    glBegin(GL_POINTS);
    glColor3ub(255, 255, 255);
    glVertex2f(-1.7f, 1.8f);
    glVertex2f(-1.3f, 1.4f);
    glVertex2f(-0.9f, 1.7f);
    glVertex2f(-0.4f, 1.3f);
    glVertex2f(-0.2f, 1.85f);
    glVertex2f(0.5f, 1.75f);
    glVertex2f(0.8f, 1.4f);
    glVertex2f(1.2f, 1.8f);
    glVertex2f(1.6f, 1.5f);
    glVertex2f(1.85f, 1.85f);
    glEnd();

    moon1();

    cloud1();
    cloud2();
    cloud3();
    cloud4();

    road1();
    river1();
    bush1();

    building1();
    building2();
    building3();
    building4();

    car1();
    car2();
    car3();
    car4();

    bus1();
    bus2();

    boat1();
    boat2();
    boat3();

    tree1();
    tree2();
    tree3();

    lamppost1();
    lamppost2();
    lamppost3();

    if (isRaining) {
        drawRaindrops();
    }

    // Darkening Effect
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBegin(GL_QUADS);
    glColor4f(0.0f, 0.02f, 0.12f, 0.45f);
    glVertex2f(-2.0f, -2.0f);
    glVertex2f( 2.0f, -2.0f);
    glVertex2f( 2.0f,  2.0f);
    glVertex2f(-2.0f,  2.0f);
    glEnd();
    glDisable(GL_BLEND);
}

void car_busAnimation() //Anm1
{
    // Car & bus movement
    if (position > 3.5f)
    {
        position = -3.5f;
    }
    position += speed;
}

void boatAnimation()  //Anm2
{
    // Boat movement
    if (boatPosition > 3.5f)
    {
        boatPosition = -3.5f;
    }
    boatPosition += boatSpeed;
}

void cloudAnimation()  //Anm3
{
    // Cloud movement (left to right)
    if (cloudPosition > 3.5f)
        cloudPosition = -3.5f;
    cloudPosition += cloudSpeed;
}

void treeleafAnimation(int value)  //Anm4
{
    // Tree leaf movement (oscillating back and forth)
    leafOffset = 0.01f * sin(value * 0.2f);
}

void rainAnimation()  //Anm5
{
    //Raining Effect
    if (isRaining)
    {
        for (int i = 0; i < totalDrops; i++) {
            dropY[i] -= 0.08f;

            if (dropY[i] <= -2.0f) {
                for (int j = i; j < totalDrops - 1; j++) {
                    dropX[j] = dropX[j + 1];
                    dropY[j] = dropY[j + 1];
                }
                totalDrops--;
                i--;
            }
        }

        for (int i = 0; i < 8; i++) {
            addDrop();
        }
    }
}

void update(int value)
{
    car_busAnimation();

    boatAnimation();

    cloudAnimation();

    treeleafAnimation(value);

    rainAnimation();

    glutPostRedisplay();
    glutTimerFunc(50, update, value+1);
}

void handleMouse(int button, int state, int x, int y)  //Anm6
{
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        boatSpeed += 0.02f;
    }
    if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN)
    {
        boatSpeed -= 0.02f;
        if (boatSpeed < 0.0f)
        {
            boatSpeed = 0.0f;
        }
    }

    glutPostRedisplay();
}

void handleKeypress(unsigned char key, int x, int y)  //Anm7
{
    switch (key)
    {
    case 'n':
        isNight = true;
        break;
    case 'd':
        isNight = false;
        break;

    case 'a':
        speed = 0.05f;
        break;
    case 's':
        speed = 0.0f;
        break;
    case 'w':
        speed += 0.02f;
        break;
    case 'e':
        speed -= 0.02f;
        break;

    case 'r':
        isRaining = !isRaining;
        if (!isRaining)
        {
            totalDrops = 0;
        }
        break;
    }

    glutPostRedisplay();
}

void display()
{
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // Set background color to black and opaque
	glClear(GL_COLOR_BUFFER_BIT);         // Clear the color buffer (background)
	glLineWidth(5.5);


	if (isNight) {
        nightscene();
    } else {
        dayscene();
    }


	glFlush();  // Render now

}


/* Main function: GLUT runs as a console application starting at main()  */
int main(int argc, char** argv) {
	glutInit(&argc, argv);                 // Initialize GLUT
	glutInitWindowSize(676, 620);   // Set the window's initial width & height
	glutCreateWindow("CG-Final-Project"); // Create a window with the given title

	glutDisplayFunc(display); // Register display callback handler for window re-paint
	glutTimerFunc(0, update, 0);
	glutKeyboardFunc(handleKeypress);
	glutMouseFunc(handleMouse);
	gluOrtho2D(-2,2,-2,2);
	glutMainLoop();           // Enter the event-processing loop
	return 0;
}

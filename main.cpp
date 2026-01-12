#include <GL/glut.h>
#include <cmath>

// ================= KAMERA (Iqbal) =================
float camAngle = 30;
float camElev  = 18;
float camDist  = 90;

// ================= SCALE GEDUNG =================
float buildingScale = 1.0f;


// ================= LIGHT MODE =================
int lightMode = 0; // 0 = siang/sore, 1 = malam
// ============= TRAFFIC LIGHT =============
int trafficState = 1;   // 0 = vertikal merah, 1 = vertikal hijau
float trafficTimer = 0;
enum LightDir { NORTH, EAST, SOUTH, WEST };
#define RED   0
#define GREEN 1

float stopLineX = -5.0f;   // posisi berhenti sebelum lampu
bool carStopped = false;
//sampe sini
// ============= CAR (Ahmad Adi =============
float carX = -25.0f;
float carZ = 0.0f;
float carSpeed = 0.4f;
float wheelRotation = 0.0f;


// =============== WARNA ====================
void setColor(float r,float g,float b){ glColor3f(r,g,b); }

// =============== QUAD =====================
void drawQuad(float w,float h){
    glBegin(GL_QUADS);
        glVertex3f(-w/2,0,-h/2);
        glVertex3f( w/2,0,-h/2);
        glVertex3f( w/2,0, h/2);
        glVertex3f(-w/2,0, h/2);
    glEnd();
}
//samp sini
// =============== RUMPUT (Rifki) ===================
void drawGrass(){
    setColor(0.12f,0.35f,0.12f);
    glPushMatrix();
        glTranslatef(0,-0.05f,0);
        drawQuad(420,420);
    glPopMatrix();
}
//sampe sini
// ================= JALAN (Iqbal) ==================
void drawRoad(){
    setColor(0.05f,0.05f,0.05f);
    drawQuad(34,280);
    glPushMatrix();
        glRotatef(90,0,1,0);
        drawQuad(34,280);
    glPopMatrix();
}

// ============== MARKA =====================
void drawMarka(float len,bool vert){
    setColor(1,1,1);
    for(float i=-len/2;i<len/2;i+=12){
        if(i>-30 && i<30) continue;
        glPushMatrix();
            if(vert){
                glTranslatef(0,0.03f,i);
                drawQuad(0.6f,5);
            }else{
                glTranslatef(i,0.03f,0);
                drawQuad(5,0.6f);
            }
        glPopMatrix();
    }
}

// ============== ZEBRA =====================
void drawZebra(float x,float z,bool hor){
    setColor(1,1,1);
    for(int i=-6;i<=6;i++){
        glPushMatrix();
            glTranslatef(x,0.03f,z);
            if(hor) glTranslatef(i*2,0,0);
            else    glTranslatef(0,0,i*2);
            if(hor) drawQuad(1.4f,4);
            else    drawQuad(4,1.4f);
        glPopMatrix();
    }
}
//sampe sini
// ================= POHON (Rifki) ==================
void drawTree(float x,float z){
    glPushMatrix();
        glTranslatef(x,0,z);

        setColor(0.45f,0.3f,0.15f);
        glPushMatrix();
            glTranslatef(0,3,0);
            glScalef(1.2f,6,1.2f);
            glutSolidCube(1);
        glPopMatrix();

        setColor(0.1f,0.55f,0.25f);
        glPushMatrix();
            glTranslatef(0,7,0);
            glutSolidSphere(4,25,25);
        glPopMatrix();
    glPopMatrix();
}

// ===== POHON PINGGIR JALAN =====
void drawRoadSideTreesNearBuildings(){
    float x = 28;
    float z1 = 80;
    float z2 = -80;

    drawTree( x, z1); drawTree( x, z1+12); drawTree( x, z1-12);
    drawTree(-x, z1); drawTree(-x, z1+12); drawTree(-x, z1-12);

    drawTree( x, z2); drawTree( x, z2+12); drawTree( x, z2-12);
    drawTree(-x, z2); drawTree(-x, z2+12); drawTree(-x, z2-12);
}
//sampe sini
// ============ JENDELA GEDUNG (Iqbak) ============
void drawWindowsPerFloor(float w,float h,float zPos){
    setColor(1.0f,0.9f,0.25f);
    float floorHeight = 3.5f;
    for(float y=2;y<h-2;y+=floorHeight){
        for(float x=-w/2+2;x<=w/2-2;x+=3){
            glPushMatrix();
                glTranslatef(x,y,zPos);
                drawQuad(1.2f,1.6f);
            glPopMatrix();
        }
    }
}

// ================= GEDUNG =================
void drawBuilding(float x,float z,float w,float d,float h){
    glPushMatrix();
        glTranslatef(x,0,z);
        glScalef(buildingScale, buildingScale, buildingScale);

        glPushMatrix();
            glTranslatef(0,h/2,0);
            setColor(0.05f,0.05f,0.07f);
            glScalef(w,h,d);
            glutSolidCube(1);
        glPopMatrix();

        glPushMatrix();
            glTranslatef(0,0,d/2+0.02f);
            drawWindowsPerFloor(w,h,0);
        glPopMatrix();

        glPushMatrix();
            glTranslatef(0,0,-d/2-0.02f);
            drawWindowsPerFloor(w,h,0);
        glPopMatrix();

        glPushMatrix();
            glTranslatef(0,h+2,0);
            setColor(0.1f,0.1f,0.1f);
            glScalef(w*0.6f,4,d*0.6f);
            glutSolidCube(1);
        glPopMatrix();
    glPopMatrix();
}

// ============ GEDUNG ============
void drawBuildings(){
    float j = 100;
    drawBuilding(-j,  j, 22,22,42);
    drawBuilding( j,  j, 20,20,36);
    drawBuilding(-j, -j, 24,24,48);
}
//sampe sini
// ============= TRAFFIC LIGHT MODEL (Ahmad)  =============
void drawTrafficLight(float x, float z, LightDir dir){
    glPushMatrix();
    glTranslatef(x, 0, z);

    if(dir == EAST)  glRotatef(90, 0,1,0);
    if(dir == SOUTH) glRotatef(180,0,1,0);
    if(dir == WEST)  glRotatef(270,0,1,0);

    bool greenNS = (trafficState == 1);
    bool isNS = (dir == NORTH || dir == SOUTH);

    // TIANG
    setColor(0.2f,0.2f,0.2f);
    glPushMatrix();
        glTranslatef(0,4,0);
        glScalef(0.5f,8,0.5f);
        glutSolidCube(1);
    glPopMatrix();

    // KEPALA
    glTranslatef(0,8.5f,0);
    setColor(0.05f,0.05f,0.05f);
    glPushMatrix();
        glScalef(1.6f,3.6f,1);
        glutSolidCube(1);
    glPopMatrix();

    // LAMPU
    glPushMatrix();
    glTranslatef(0,0,0.6f);

    // MERAH
    if((isNS && !greenNS) || (!isNS && greenNS))
        setColor(1,0,0);
    else
        setColor(0.3f,0,0);
    glTranslatef(0,1.1f,0);
    glutSolidSphere(0.35,20,20);

    // KUNING
    setColor(0.9f,0.7f,0.1f);
    glTranslatef(0,-1.1f,0);
    glutSolidSphere(0.35,20,20);

    // HIJAU
    if((isNS && greenNS) || (!isNS && !greenNS))
        setColor(0,1,0);
    else
        setColor(0,0.3f,0);
    glTranslatef(0,-1.1f,0);
    glutSolidSphere(0.35,20,20);

    glPopMatrix();
    glPopMatrix();
}

//Smape sini
// ================= BULAN (WARNA BERUBAH) Rifki =================
void drawMoon(){
    GLfloat amb[4], dif[4], emis[4];

    if(lightMode == 0){
        // SIANG / SORE ? PUTIH
        amb[0]=0.8f; amb[1]=0.8f; amb[2]=0.8f; amb[3]=1;
        dif[0]=1.0f; dif[1]=1.0f; dif[2]=1.0f; dif[3]=1;
        emis[0]=0.3f; emis[1]=0.3f; emis[2]=0.3f; emis[3]=1;
    }else{
        // MALAM ? SENJA KEKUNINGAN
        amb[0]=0.3f; amb[1]=0.28f; amb[2]=0.2f; amb[3]=1;
        dif[0]=0.95f; dif[1]=0.9f; dif[2]=0.7f; dif[3]=1;
        emis[0]=0.6f; emis[1]=0.55f; emis[2]=0.4f; emis[3]=1;
    }

    glMaterialfv(GL_FRONT, GL_AMBIENT,  amb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE,  dif);
    glMaterialfv(GL_FRONT, GL_EMISSION, emis);

    glPushMatrix();
        glTranslatef(0,55,-65);
        glutSolidSphere(6,40,40);
    glPopMatrix();

    GLfloat noEmis[] = {0,0,0,1};
    glMaterialfv(GL_FRONT, GL_EMISSION, noEmis);
}

// ================= LIGHTING =================
void setupLighting(){
    if(lightMode == 0){
        // SIANG / SORE
        GLfloat amb[] = {0.5f,0.4f,0.3f,1};
        GLfloat dif[] = {1.0f,0.8f,0.6f,1};
        GLfloat pos[] = {-80,60,40,1};

        glLightfv(GL_LIGHT0,GL_POSITION,pos);
        glLightfv(GL_LIGHT0,GL_AMBIENT, amb);
        glLightfv(GL_LIGHT0,GL_DIFFUSE, dif);
        glDisable(GL_LIGHT1);
    }else{
        // MALAM (CAHAYA BULAN)
        GLfloat amb[] = {0.05f,0.05f,0.1f,1};
        GLfloat dif[] = {0.4f,0.4f,0.6f,1};
        GLfloat pos[] = {0,55,-65,1};

        glEnable(GL_LIGHT1);
        glLightfv(GL_LIGHT1,GL_POSITION,pos);
        glLightfv(GL_LIGHT1,GL_AMBIENT, amb);
        glLightfv(GL_LIGHT1,GL_DIFFUSE, dif);
    }
}
//sampe sini
//ahmad 
void drawCar(){
	
    glPushMatrix();
    glTranslatef(carX, 0, carZ);   // dasar mobil tepat di tanah (y=0)

    // ===== RODA =====
    setColor(0.1f, 0.1f, 0.4f);

    float wheelRadius = 0.4f;

    for(float x=-2; x<=2; x+=4){
        for(float z=-1.2f; z<=1.2f; z+=2.4f){
            glPushMatrix();
            glTranslatef(x, wheelRadius, z);
			glRotatef(wheelRotation, 0,0,1);   // rotasi roda
			glutSolidTorus(0.15f, wheelRadius, 16, 24);
			setColor(0.9f,0.9f,0.9f);
			glBegin(GL_LINES);
			glVertex3f(0,0, wheelRadius);
			glVertex3f(0,0,-wheelRadius);
			glEnd();

            glPopMatrix();
        }
    }

    // ===== BADAN =====
    setColor(0.8f,0.1f,0.1f);
    glPushMatrix();
        glTranslatef(0, wheelRadius + 0.75f, 0);
        glScalef(5, 1.5f, 2.5f);
        glutSolidCube(1);
    glPopMatrix();

    // ===== ATAP =====
    setColor(0.9f,0.3f,0.3f);
    glPushMatrix();
        glTranslatef(0, wheelRadius + 1.6f, 0);
        glScalef(3, 1.2f, 2.2f);
        glutSolidCube(1);
    glPopMatrix();

    glPopMatrix();
}

//sampe sini
// ================= SCENE =================
void drawScene(){
    drawGrass();
    drawRoad();
    drawMarka(280,true);
    drawMarka(280,false);
	drawCar();

    drawZebra(0,20,true);
    drawZebra(0,-20,true);
    drawZebra(20,0,false);
    drawZebra(-20,0,false);

    drawRoadSideTreesNearBuildings();
    drawBuildings();
    drawMoon();
    // TRAFFIC LIGHTS
	drawTrafficLight( 18,  18, WEST);
	drawTrafficLight(-18,  18, SOUTH);
	drawTrafficLight(-18, -18, EAST);
	drawTrafficLight( 18, -18, NORTH);


}

// ================= DISPLAY =================
void display(){
    glClearColor(0.05f,0.07f,0.15f,1);
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);
    glEnable(GL_COLOR_MATERIAL);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60,16.0/9.0,1,500);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    float a=camAngle*M_PI/180;
    float e=camElev*M_PI/180;
    gluLookAt(
        camDist*cos(e)*sin(a),
        camDist*sin(e),
        camDist*cos(e)*cos(a),
        0,6,0, 0,1,0
    );

    setupLighting();
    drawScene();

    glutSwapBuffers();
}
// ============= TRAFFIC LIGHT LOGIC =============
// ============= TRAFFIC LIGHT LOGIC =============
    // ===== LOGIKA BERHENTI MOBIL =====
    void updateTraffic(){
    trafficTimer += 0.016f;   // ~60 FPS

    // Ganti lampu tiap 5 detik
    if(trafficTimer > 5.0f){
        trafficState = (trafficState == GREEN) ? RED : GREEN;
        trafficTimer = 0;
    }

    // ===== LOGIKA BERHENTI MOBIL =====
    float stopDistance = stopLineX;  // posisi berhenti sebelum lampu
    if(trafficState == RED && carX < stopDistance){
        // lampu merah, dan mobil belum melewati stop line
        carStopped = true;
    } else {
        // lampu hijau atau mobil sudah melewati stop line
        carStopped = false;
    }

    // Gerakan mobil
    if(!carStopped){
        carX += carSpeed;
        wheelRotation -= carSpeed * 8;
    }

    // Reset posisi mobil
    if(carX > 140){
        carX = -25;
        carStopped = false;
    }
}
// ================= INPUT =================
void keyboard(unsigned char k,int,int){
    if(k=='a') camAngle-=3;
    if(k=='d') camAngle+=3;
    if(k=='w') camElev+=2;
    if(k=='s') camElev-=2;
    if(k=='q') camDist-=3;
    if(k=='e') camDist+=3;

    if(k=='x') buildingScale += 0.1f;
    if(k=='y' && buildingScale > 0.3f) buildingScale -= 0.1f;

    if(k=='1') lightMode = 0;
    if(k=='2') lightMode = 1;

    if(k==27) exit(0);
    glutPostRedisplay();
}
// ============= TIMER SYSTEM =============
void timer(int){
    updateTraffic();
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

// ================= MAIN =================
int main(int argc,char** argv){
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE|GLUT_DEPTH|GLUT_RGBA);
    glutInitWindowSize(1280,720);
    glutCreateWindow("Kelompok 6");

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(0, timer, 0);

    glutMainLoop();
    return 0;
}

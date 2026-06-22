#include <GL/glut.h>
#include <GL/glu.h>
#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

// Variables para el control de la cámara
float cameraAngleX = 20.0f;
float cameraAngleY = -30.0f;
float cameraDistance = 35.0f;

// Variables para el control del mouse
int lastMouseX = 0, lastMouseY = 0;
bool mouseLeftDown = false;

// Variable para alternar el tipo de luz (Direccional vs Puntual)
bool isDirectionalLight = true;

// Variable para alternar texturas ON/OFF
bool texturesEnabled = true;

// IDs para las texturas
GLuint texGrass, texBrick, texRoof, texWood, texLeaves, texDoor, texWindow;

// Función para cargar texturas
GLuint loadTexture(const char* filename) {
    GLuint textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    // Configurar repetición y filtros 
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width, height, nrChannels;
    // Voltear la imagen al cargar para alinearla con OpenGL
    stbi_set_flip_vertically_on_load(true); 
    unsigned char *data = stbi_load(filename, &width, &height, &nrChannels, 0);
    
    if (data) {
        GLenum format = (nrChannels == 4) ? GL_RGBA : GL_RGB;
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    } else {
        std::cerr << "Error al cargar textura: " << filename << std::endl;
    }
    stbi_image_free(data);
    return textureID;
}

void drawTerrain() {
    if (texturesEnabled) {
        // Material neutro para no teñir la textura
        GLfloat matAmbient[] = { 0.8f, 0.8f, 0.8f, 1.0f };
        GLfloat matDiffuse[] = { 1.0f, 1.0f, 1.0f, 1.0f };
        GLfloat matSpecular[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        GLfloat matShininess[] = { 0.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, matAmbient);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, matDiffuse);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, matSpecular);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, matShininess);
        glBindTexture(GL_TEXTURE_2D, texGrass);
    } else {
        // Material verde (sin textura)
        GLfloat matAmbient[] = { 0.2f, 0.4f, 0.2f, 1.0f };
        GLfloat matDiffuse[] = { 0.3f, 0.8f, 0.3f, 1.0f };
        GLfloat matSpecular[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        GLfloat matShininess[] = { 0.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, matAmbient);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, matDiffuse);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, matSpecular);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, matShininess);
    }

    // Plano de 40x40 
    glBegin(GL_QUADS);
        glNormal3f(0.0f, 1.0f, 0.0f); // Normal apuntando hacia arriba
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-20.0f, 0.0f,  20.0f);
        glTexCoord2f(10.0f, 0.0f); glVertex3f( 20.0f, 0.0f,  20.0f); // Repetir textura 10 veces para evitar estiramiento
        glTexCoord2f(10.0f, 10.0f); glVertex3f( 20.0f, 0.0f, -20.0f);
        glTexCoord2f(0.0f, 10.0f); glVertex3f(-20.0f, 0.0f, -20.0f);
    glEnd();
}

void drawHouse() {
    glPushMatrix();
    glTranslatef(-5.0f, 0.0f, 0.0f);

    // --- PAREDES DE LA CASA --- 
    if (texturesEnabled) {
        // Material neutro para no teñir la textura de ladrillo
        GLfloat wallAmbient[] = { 0.8f, 0.8f, 0.8f, 1.0f };
        GLfloat wallDiffuse[] = { 1.0f, 1.0f, 1.0f, 1.0f };
        GLfloat wallSpecular[] = { 0.1f, 0.1f, 0.1f, 1.0f };
        GLfloat wallShininess[] = { 10.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, wallAmbient);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, wallDiffuse);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, wallSpecular);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, wallShininess);
        glBindTexture(GL_TEXTURE_2D, texBrick);
    } else {
        // Material rojo (sin textura)
        GLfloat wallAmbient[] = { 0.4f, 0.2f, 0.2f, 1.0f };
        GLfloat wallDiffuse[] = { 0.8f, 0.3f, 0.3f, 1.0f };
        GLfloat wallSpecular[] = { 0.1f, 0.1f, 0.1f, 1.0f };
        GLfloat wallShininess[] = { 10.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, wallAmbient);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, wallDiffuse);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, wallSpecular);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, wallShininess);
    }
    
    glBegin(GL_QUADS);
        // Pared frontal
        glNormal3f(0.0f, 0.0f, 1.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-3.0f, 0.0f,  3.0f);
        glTexCoord2f(2.0f, 0.0f); glVertex3f( 3.0f, 0.0f,  3.0f);
        glTexCoord2f(2.0f, 2.0f); glVertex3f( 3.0f, 4.0f,  3.0f);
        glTexCoord2f(0.0f, 2.0f); glVertex3f(-3.0f, 4.0f,  3.0f);
        // Pared posterior
        glNormal3f(0.0f, 0.0f, -1.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f( 3.0f, 0.0f, -3.0f);
        glTexCoord2f(2.0f, 0.0f); glVertex3f(-3.0f, 0.0f, -3.0f);
        glTexCoord2f(2.0f, 2.0f); glVertex3f(-3.0f, 4.0f, -3.0f);
        glTexCoord2f(0.0f, 2.0f); glVertex3f( 3.0f, 4.0f, -3.0f);
        // Pared izquierda
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-3.0f, 0.0f, -3.0f);
        glTexCoord2f(2.0f, 0.0f); glVertex3f(-3.0f, 0.0f,  3.0f);
        glTexCoord2f(2.0f, 2.0f); glVertex3f(-3.0f, 4.0f,  3.0f);
        glTexCoord2f(0.0f, 2.0f); glVertex3f(-3.0f, 4.0f, -3.0f);
        // Pared derecha
        glNormal3f(1.0f, 0.0f, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f( 3.0f, 0.0f,  3.0f);
        glTexCoord2f(2.0f, 0.0f); glVertex3f( 3.0f, 0.0f, -3.0f);
        glTexCoord2f(2.0f, 2.0f); glVertex3f( 3.0f, 4.0f, -3.0f);
        glTexCoord2f(0.0f, 2.0f); glVertex3f( 3.0f, 4.0f,  3.0f);
    glEnd();

    // Triángulos de soporte para el techo (mismo material de paredes) 
    glBegin(GL_TRIANGLES);
        glNormal3f(0.0f, 0.0f, 1.0f);
        glTexCoord2f(0.0f, 2.0f); glVertex3f(-3.0f, 4.0f,  3.0f);
        glTexCoord2f(2.0f, 2.0f); glVertex3f( 3.0f, 4.0f,  3.0f);
        glTexCoord2f(1.0f, 3.5f); glVertex3f( 0.0f, 7.0f,  3.0f);
        
        glNormal3f(0.0f, 0.0f, -1.0f);
        glTexCoord2f(2.0f, 2.0f); glVertex3f( 3.0f, 4.0f, -3.0f);
        glTexCoord2f(0.0f, 2.0f); glVertex3f(-3.0f, 4.0f, -3.0f);
        glTexCoord2f(1.0f, 3.5f); glVertex3f( 0.0f, 7.0f, -3.0f);
    glEnd();

    // --- TECHO DE LA CASA --- 
    if (texturesEnabled) {
        // Material neutro para no teñir la textura de tejas
        GLfloat roofAmbient[] = { 0.8f, 0.8f, 0.8f, 1.0f };
        GLfloat roofDiffuse[] = { 1.0f, 1.0f, 1.0f, 1.0f };
        GLfloat roofSpecular[] = { 0.2f, 0.2f, 0.2f, 1.0f };
        GLfloat roofShininess[] = { 30.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, roofAmbient);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, roofDiffuse);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, roofSpecular);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, roofShininess);
        glBindTexture(GL_TEXTURE_2D, texRoof);
    } else {
        // Material plomo/gris (sin textura)
        GLfloat roofAmbient[] = { 0.3f, 0.3f, 0.3f, 1.0f };
        GLfloat roofDiffuse[] = { 0.6f, 0.6f, 0.6f, 1.0f };
        GLfloat roofSpecular[] = { 0.2f, 0.2f, 0.2f, 1.0f };
        GLfloat roofShininess[] = { 30.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, roofAmbient);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, roofDiffuse);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, roofSpecular);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, roofShininess);
    }

    glBegin(GL_QUADS);
        // Techo izquierdo (orden CCW visto desde afuera)
        glNormal3f(-0.707f, 0.707f, 0.0f);
        glTexCoord2f(0.0f, 2.0f); glVertex3f( 0.0f, 7.0f,  3.0f);
        glTexCoord2f(2.0f, 2.0f); glVertex3f( 0.0f, 7.0f, -3.0f);
        glTexCoord2f(2.0f, 0.0f); glVertex3f(-3.0f, 4.0f, -3.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-3.0f, 4.0f,  3.0f);
        // Techo derecho (orden CCW visto desde afuera)
        glNormal3f(0.707f, 0.707f, 0.0f);
        glTexCoord2f(0.0f, 2.0f); glVertex3f( 0.0f, 7.0f, -3.0f);
        glTexCoord2f(2.0f, 2.0f); glVertex3f( 0.0f, 7.0f,  3.0f);
        glTexCoord2f(2.0f, 0.0f); glVertex3f( 3.0f, 4.0f,  3.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f( 3.0f, 4.0f, -3.0f);
    glEnd();

    glPopMatrix();
}

void drawDoorAndWindows() {
    glPushMatrix();
    glTranslatef(-5.0f, 0.0f, 0.0f);

    // Material para puerta y ventanas (neutro para no teñir la textura)
    GLfloat dwAmbient[] = { 0.6f, 0.6f, 0.6f, 1.0f };
    GLfloat dwDiffuse[] = { 0.9f, 0.9f, 0.9f, 1.0f };
    GLfloat dwSpecular[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    GLfloat dwShininess[] = { 20.0f };

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, dwAmbient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, dwDiffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, dwSpecular);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, dwShininess);

    // === PUERTA (pared frontal, z=3.0) ===
    glBindTexture(GL_TEXTURE_2D, texDoor);
    glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, 1.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-0.75f, 0.0f, 3.01f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f( 0.75f, 0.0f, 3.01f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f( 0.75f, 2.8f, 3.01f);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-0.75f, 2.8f, 3.01f);
    glEnd();

    // === VENTANAS ===
    glBindTexture(GL_TEXTURE_2D, texWindow);

    // Ventana en pared frontal (izquierda de la puerta)
    glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, 1.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-2.5f, 1.5f, 3.01f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.3f, 1.5f, 3.01f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.3f, 3.0f, 3.01f);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-2.5f, 3.0f, 3.01f);
    glEnd();

    // Ventana en pared frontal (derecha de la puerta)
    glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, 1.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f( 1.3f, 1.5f, 3.01f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f( 2.5f, 1.5f, 3.01f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f( 2.5f, 3.0f, 3.01f);
        glTexCoord2f(0.0f, 1.0f); glVertex3f( 1.3f, 3.0f, 3.01f);
    glEnd();

    // Ventana en pared izquierda
    glBegin(GL_QUADS);
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-3.01f, 1.5f,  0.8f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(-3.01f, 1.5f, -0.8f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(-3.01f, 3.0f, -0.8f);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-3.01f, 3.0f,  0.8f);
    glEnd();

    // Ventana en pared derecha
    glBegin(GL_QUADS);
        glNormal3f(1.0f, 0.0f, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f( 3.01f, 1.5f, -0.8f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f( 3.01f, 1.5f,  0.8f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f( 3.01f, 3.0f,  0.8f);
        glTexCoord2f(0.0f, 1.0f); glVertex3f( 3.01f, 3.0f, -0.8f);
    glEnd();

    glPopMatrix();
}

void drawTree() {
    glPushMatrix();
    glTranslatef(6.0f, 0.0f, 4.0f);

    // --- TRONCO DEL ÁRBOL --- 
    if (texturesEnabled) {
        // Material neutro para no teñir la textura de madera
        GLfloat woodAmbient[] = { 0.8f, 0.8f, 0.8f, 1.0f };
        GLfloat woodDiffuse[] = { 1.0f, 1.0f, 1.0f, 1.0f };
        GLfloat woodSpecular[] = { 0.1f, 0.1f, 0.1f, 1.0f };
        GLfloat woodShininess[] = { 5.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, woodAmbient);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, woodDiffuse);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, woodSpecular);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, woodShininess);
        glBindTexture(GL_TEXTURE_2D, texWood);
    } else {
        // Material marrón (sin textura)
        GLfloat woodAmbient[] = { 0.3f, 0.2f, 0.1f, 1.0f };
        GLfloat woodDiffuse[] = { 0.6f, 0.4f, 0.2f, 1.0f };
        GLfloat woodSpecular[] = { 0.1f, 0.1f, 0.1f, 1.0f };
        GLfloat woodShininess[] = { 5.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, woodAmbient);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, woodDiffuse);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, woodSpecular);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, woodShininess);
    }

    GLUquadric* quad = gluNewQuadric();
    gluQuadricNormals(quad, GLU_SMOOTH); // Genera normales para iluminación
    gluQuadricTexture(quad, GL_TRUE);    // Genera coordenadas de textura

    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quad, 0.8f, 0.8f, 4.0f, 16, 16);
    glPopMatrix();

    // --- COPA DEL ÁRBOL --- 
    if (texturesEnabled) {
        // Material neutro para no teñir la textura de hojas
        GLfloat leavesAmbient[] = { 0.8f, 0.8f, 0.8f, 1.0f };
        GLfloat leavesDiffuse[] = { 1.0f, 1.0f, 1.0f, 1.0f };
        GLfloat leavesSpecular[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        GLfloat leavesShininess[] = { 0.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, leavesAmbient);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, leavesDiffuse);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, leavesSpecular);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, leavesShininess);
        glBindTexture(GL_TEXTURE_2D, texLeaves);
    } else {
        // Material verde (sin textura)
        GLfloat leavesAmbient[] = { 0.1f, 0.4f, 0.1f, 1.0f };
        GLfloat leavesDiffuse[] = { 0.2f, 0.8f, 0.2f, 1.0f };
        GLfloat leavesSpecular[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        GLfloat leavesShininess[] = { 0.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, leavesAmbient);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, leavesDiffuse);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, leavesSpecular);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, leavesShininess);
    }

    glTranslatef(0.0f, 5.0f, 0.0f);
    gluSphere(quad, 2.5f, 20, 20); 

    gluDeleteQuadric(quad);
    glPopMatrix();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    gluLookAt(0.0, 15.0, cameraDistance,  
              0.0, 0.0, 0.0,              
              0.0, 1.0, 0.0);             

    glRotatef(cameraAngleX, 1.0f, 0.0f, 0.0f);
    glRotatef(cameraAngleY, 0.0f, 1.0f, 0.0f);

    // Actualizamos la posición de la luz por si alternamos entre puntual/direccional
    // o rotamos la cámara (al estar después de LookAt y las rotaciones, la luz acompaña la escena o se fija,
    // en este caso la declaramos aquí para que rote con el mundo o se quede fija. 
    // Para que actúe como sol en el mundo, la configuramos aquí:
    // El cuarto valor define el tipo de luz: 0.0 = Direccional, 1.0 = Puntual
    GLfloat lightPosition[] = { -10.0f, 20.0f, 10.0f, isDirectionalLight ? 0.0f : 1.0f }; 
    glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);

    // Activar o desactivar texturas según el estado
    if (texturesEnabled) {
        glEnable(GL_TEXTURE_2D);
    } else {
        glDisable(GL_TEXTURE_2D);
    }

    drawTerrain();
    drawHouse();
    if (texturesEnabled) {
        drawDoorAndWindows(); // Solo se dibujan con texturas activas
    }
    drawTree();

    glutSwapBuffers();
}

void init() {
    glClearColor(0.5f, 0.7f, 1.0f, 1.0f); 

    // 1. Configuración del sombreado y profundidad
    glShadeModel(GL_SMOOTH); 
    // glEnable(GL_CULL_FACE); // Desactivado para ver superficies desde ambos lados
    glEnable(GL_DEPTH_TEST); 
    glDepthFunc(GL_LEQUAL); 
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST); 

    // 2. Activación del sistema de iluminación 
    glEnable(GL_LIGHTING); 
    glEnable(GL_LIGHT0); 

    // 3. Configuración de los componentes de la Luz 
    GLfloat lightAmbient[] = { 0.3f, 0.3f, 0.3f, 1.0f }; 
    GLfloat lightDiffuse[] = { 0.8f, 0.8f, 0.8f, 1.0f }; 
    GLfloat lightSpecular[] = { 1.0f, 1.0f, 1.0f, 1.0f }; 

    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient); 
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffuse); 
    glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpecular); 

    // 4. Habilitar Texturas 2D 
    glEnable(GL_TEXTURE_2D);

    // 5. Cargar las texturas PNG provistas 
    texGrass = loadTexture("grass.png");
    texBrick = loadTexture("brick.png");
    texRoof = loadTexture("roof.png");
    texWood = loadTexture("wood.png");
    texLeaves = loadTexture("leaves.png");
    texDoor = loadTexture("puerta.png");
    texWindow = loadTexture("ventana.png");
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    float aspect = (float)w / (float)h;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, aspect, 1.0f, 100.0f);

    glMatrixMode(GL_MODELVIEW);
}

// Control del teclado estándar
void keyboard(unsigned char key, int x, int y) {
    if (key == 'l' || key == 'L') {
        isDirectionalLight = !isDirectionalLight;
        if (isDirectionalLight) {
            std::cout << "Luz Direccional activada." << std::endl;
        } else {
            std::cout << "Luz Puntual activada." << std::endl;
        }
        glutPostRedisplay();
    }
    if (key == 't' || key == 'T') {
        texturesEnabled = !texturesEnabled;
        if (texturesEnabled) {
            std::cout << "Texturas ACTIVADAS." << std::endl;
        } else {
            std::cout << "Texturas DESACTIVADAS (solo materiales)." << std::endl;
        }
        glutPostRedisplay();
    }
    // Zoom con teclas + y -
    if (key == '+' || key == '=') {
        cameraDistance -= 2.0f;
        if (cameraDistance < 5.0f) cameraDistance = 5.0f;
        glutPostRedisplay();
    }
    if (key == '-' || key == '_') {
        cameraDistance += 2.0f;
        if (cameraDistance > 80.0f) cameraDistance = 80.0f;
        glutPostRedisplay();
    }
}

// Callback del botón del mouse
void mouseButton(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            mouseLeftDown = true;
            lastMouseX = x;
            lastMouseY = y;
        } else {
            mouseLeftDown = false;
        }
    }
    // Zoom con la rueda del mouse
    if (button == 3) { // Scroll arriba
        cameraDistance -= 2.0f;
        if (cameraDistance < 5.0f) cameraDistance = 5.0f;
        glutPostRedisplay();
    }
    if (button == 4) { // Scroll abajo
        cameraDistance += 2.0f;
        if (cameraDistance > 80.0f) cameraDistance = 80.0f;
        glutPostRedisplay();
    }
}

// Callback del movimiento del mouse (arrastrar)
void mouseMotion(int x, int y) {
    if (mouseLeftDown) {
        cameraAngleY += (x - lastMouseX) * 0.5f;
        cameraAngleX += (y - lastMouseY) * 0.5f;
        lastMouseX = x;
        lastMouseY = y;
        glutPostRedisplay();
    }
}

// Teclado especial para girar la escena
void specialKeys(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_LEFT:  cameraAngleY -= 5.0f; break;
        case GLUT_KEY_RIGHT: cameraAngleY += 5.0f; break;
        case GLUT_KEY_UP:    cameraAngleX -= 5.0f; break;
        case GLUT_KEY_DOWN:  cameraAngleX += 5.0f; break;
    }
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Laboratorio 9 - Texturas, Materiales e Iluminacion");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);      // Teclas normales
    glutSpecialFunc(specialKeys);    // Flechas direccionales
    glutMouseFunc(mouseButton);      // Click del mouse
    glutMotionFunc(mouseMotion);     // Arrastrar con el mouse

    std::cout << "========================================" << std::endl;
    std::cout << "  Controles de la Escena" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << " Mouse (click izq + arrastrar): Rotar" << std::endl;
    std::cout << " Rueda del mouse / +,-: Zoom" << std::endl;
    std::cout << " Flechas Direccionales: Rotar" << std::endl;
    std::cout << " Tecla 'L': Alternar Direccional/Puntual" << std::endl;
    std::cout << " Tecla 'T': Alternar Texturas ON/OFF" << std::endl;
    std::cout << "========================================" << std::endl;

    glutMainLoop();
    return 0;
}
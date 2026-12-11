#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
#include <GL/glu.h>
#include <GL/glut.h>
#include <cmath>
#include <iostream>
#include <ctime>
#include <bits/stdc++.h>
#define Alto 600
#define Ancho 800
#define Num_Blo_x 6
#define Num_Blo_y 7
float Pi = std::numbers::pi_v<float>;
GLuint texturaFondo;

class Circulo{
    private:
        float x=0.0,y=-0.5,radio=0.007,Angulo;
        float Aum_Vel=0.99;
    public:
        void Reiniciar_Circulo(){
            x=0.0;y=-0.5;
            Dibujar_Circulo();
        }
        void Dibujar_Circulo(){
            glColor3f(0,1,1);
            glLineWidth(3);
            glBegin(GL_LINE_LOOP);
            int Partes=10;
            for(int i=0;i<Partes;i++){
                glVertex2f(x+(radio*std::cos((2*Pi*i)/(float)Partes)),y+(radio*std::sin((2*Pi*i)/(float)Partes)));
            }
            glEnd();
            glLineWidth(1);
        }
        void Act_Ang(float Nue_Ang){Angulo = Nue_Ang;}
        void Increm_Vel(){Aum_Vel = Aum_Vel + 0.04;}
        void Rein_Vel(){Aum_Vel = 0.99;}
        void Mover(float v){
            x= x + ((Aum_Vel*v)*std::cos(Angulo));
            y= y + ((Aum_Vel*v)*std::sin(Angulo));
        }
        float Reg_Ang(){return Angulo;}
        float Reg_Pos_x(){return x;}
        float Reg_Pos_y(){return y;}
        float Reg_radio(){return radio;}
};Circulo Esfera;

class Juego{
    private:
        float LimX_0=-0.8,LimX_1=0.8,LimY_0=-0.8,LimY_1=0.8;
        float X0_Jug=-0.1,X1_Jug=0.1,Y0_Jug=-0.75;
        std::clock_t Tiempo=std::clock();
        int Inicio_Juego=0;
        float Multiplicador=1;
        float Bloques_x[Num_Blo_y][Num_Blo_x],Bloques_y[Num_Blo_y][Num_Blo_x];
        int Est_Bloques[Num_Blo_y][Num_Blo_x];
        float Divisiones_x=((LimX_1-0.02)-(LimX_0+0.02))/Num_Blo_x;
        float Divisiones_y=(LimY_1)/Num_Blo_y;
        int Puntos = 0;
        int Vidas = 3;
    public:
        void Dibujar_Limites(){
            glColor3f(1,0,0);
            glLineWidth(3);
            glBegin(GL_LINE_LOOP);
            glVertex2f(LimX_0,LimY_0);
            glVertex2f(LimX_0,LimY_1);
            glVertex2f(LimX_1,LimY_1);
            glVertex2f(LimX_1,LimY_0);
            glEnd();
            glLineWidth(1);
        }
        int Reg_Ini_Jueg(){return Inicio_Juego;}
        void Reiniciar_Jueg(){Inicio_Juego = 0;}
        int Reg_Puntos(){return Puntos;}
        void Act_Puntos(){Puntos = Puntos + 1*Multiplicador;}
        int Reg_Vidas(){return Vidas;}
        void Iniciar_Juego(){Inicio_Juego = 1;}
        void Act_Tiem(){
            while(((std::clock() - Tiempo)/(float)CLOCKS_PER_SEC) < 0.1){1;}
            Tiempo = std::clock();
        }
        float Comp_Lim(float x_cir, float y_cir, float Ang_cir,float Rad_cir){
            if( (x_cir+Rad_cir*std::cos(Pi)) <= LimX_0 || (x_cir+Rad_cir*std::cos(0)) >= LimX_1){
                if((x_cir+Rad_cir*std::cos(Pi)) <= LimX_0){
                    if(std::sin(Ang_cir) > 0 && std::cos(Ang_cir) < 0){return Ang_cir-(Ang_cir-(Pi/2))*2;}
                    else{return Ang_cir+((3*Pi/2)-Ang_cir)*2;}
                    }
                else{
                    if(std::sin(Ang_cir) > 0 && std::cos(Ang_cir) > 0){return Ang_cir+((Pi/2)-Ang_cir)*2;}
                    else{return Ang_cir-(Ang_cir-(3*Pi/2))*2;}
                }
            }
            if( (y_cir+Rad_cir*std::sin(3*Pi/2)) <= LimY_0 || (y_cir+Rad_cir*std::sin(Pi/2)) >= LimY_1){
                if((y_cir+Rad_cir*std::sin(3*Pi/2)) <= LimY_0){
                    Vidas--;
                    Inicio_Juego=0;
                }
                else{
                    if(std::sin(Ang_cir) > 0 && std::cos(Ang_cir) < 0){return Ang_cir+(Pi-Ang_cir)*2;}
                    else{return Ang_cir-(Ang_cir)*2;}
                }
            }
            return Ang_cir;
        }
        void Dibujar_Platadorma(){
            glColor3f(0,1,0);
            glLineWidth(0.5);
            glBegin(GL_LINE_LOOP);
            glVertex2f(X0_Jug,Y0_Jug);
            glVertex2f(X1_Jug,Y0_Jug);
            glEnd();
            glLineWidth(0.5);  
        }
        float Colision_Plataforma(float x_cir, float y_cir, float Ang_cir,float Rad_cir){
            if( (x_cir+Rad_cir*std::cos(0)) >= X0_Jug && (x_cir+Rad_cir*std::cos(Pi)) <= X1_Jug){
                if((y_cir+Rad_cir*std::sin(3*Pi/2)) <= Y0_Jug){
                    Multiplicador = Multiplicador + 0.2;
                    if(std::cos(Ang_cir) < 0){return Ang_cir-(Ang_cir-Pi)*2;}
                    else{return Ang_cir+(2*Pi-Ang_cir)*2;}
                }
            }
            return Ang_cir;
        }
        void Mover_Plataforma(float v){
            for(int i=0;i<10;i++){
            if( (X0_Jug + v) > LimX_0 && (X1_Jug + v) < LimX_1){
                    X0_Jug = X0_Jug + v;
                    X1_Jug = X1_Jug + v;
                }
            }
        }
        void Inicialzar_Bloques(){
            for(int i=0;i<Num_Blo_y;i++){
                for(int j=0;j<Num_Blo_x;j++){
                    Est_Bloques[i][j]=3;
                    Bloques_x[i][j]=(Divisiones_x*(j))+LimX_0+0.02;
                    Bloques_y[i][j]=(Divisiones_y*(i))+LimY_1-(LimY_1)-0.01;
                }
            }
        }
        void Dibujar_Bloques(){
            float Transp = 0.30;
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            for(int i=0;i<Num_Blo_y;i++){
                for(int j=0;j<Num_Blo_x;j++){
                    if(Est_Bloques[i][j]>0){
                        if(Est_Bloques[i][j]==3){ glColor4f(0.0f, 1.0f, 1.0f, Transp); }
                        if(Est_Bloques[i][j]==2){ glColor4f(1.0f, 0.0f, 0.8f, Transp); }
                        if(Est_Bloques[i][j]==1){ glColor4f(1.0f, 0.3f, 0.0f, Transp); }

                        glBegin(GL_QUADS);
                            glVertex2f(Bloques_x[i][j],Bloques_y[i][j]);
                            glVertex2f(Bloques_x[i][j]+Divisiones_x,Bloques_y[i][j]);
                            glVertex2f(Bloques_x[i][j]+Divisiones_x,Bloques_y[i][j]+Divisiones_y);
                            glVertex2f(Bloques_x[i][j],Bloques_y[i][j]+Divisiones_y);
                        glEnd();

                        if(Est_Bloques[i][j]==3){ glColor4f(0.4f, 1.0f, 1.0f, Transp + 0.30); }
                        if(Est_Bloques[i][j]==2){ glColor4f(1.0f, 0.4f, 0.9f, Transp + 0.30); }
                        if(Est_Bloques[i][j]==1){ glColor4f(1.0f, 0.8f, 0.0f, Transp + 0.30); }

                        glLineWidth(2.0f); 
                        glBegin(GL_LINE_LOOP);
                            glVertex2f(Bloques_x[i][j],Bloques_y[i][j]);
                            glVertex2f(Bloques_x[i][j]+Divisiones_x,Bloques_y[i][j]);
                            glVertex2f(Bloques_x[i][j]+Divisiones_x,Bloques_y[i][j]+Divisiones_y);
                            glVertex2f(Bloques_x[i][j],Bloques_y[i][j]+Divisiones_y);
                        glEnd();
                        glLineWidth(1.0f); 
                    }
                }
            }
        }
        float Colision_Bloques(float x_cir, float y_cir, float Ang_cir,float Rad_cir){
            for(int i=0;i<Num_Blo_y;i++){
                for(int j=0;j<Num_Blo_x;j++){
                    if(Est_Bloques[i][j]>0){
                        if( (x_cir+Rad_cir*std::cos(0)) >= Bloques_x[i][j] && (x_cir+Rad_cir*std::cos(Pi)) <= Bloques_x[i][j]+Divisiones_x){
                            if((y_cir+Rad_cir*std::sin(Pi/2)) >= Bloques_y[i][j] && (y_cir+Rad_cir*std::sin(3*Pi/2)) <= Bloques_y[i][j]+Divisiones_y){
                                Act_Puntos();
                                Multiplicador = Multiplicador + 0.1;
                                if(std::cos(Ang_cir) < 0 && std::sin(Ang_cir) < 0){
                                    if(abs(Bloques_y[i][j]+Divisiones_y  - y_cir+Rad_cir*std::sin(3*Pi/2)) < abs(Bloques_x[i][j]+Divisiones_x - x_cir+Rad_cir*std::cos(Pi))){
                                        Est_Bloques[i][j]=Est_Bloques[i][j]-1;
                                        return Ang_cir-(Ang_cir-Pi)*2;                                        
                                    }
                                    else{
                                        Est_Bloques[i][j]=Est_Bloques[i][j]-1;
                                        Multiplicador = Multiplicador + 0.1;
                                        return Ang_cir+((3*Pi/2)-Ang_cir)*2;
                                    }
                                }
                                if(std::cos(Ang_cir) < 0 && std::sin(Ang_cir) > 0){
                                    if(abs(Bloques_y[i][j] - y_cir+Rad_cir*std::sin(Pi/2)) < abs(Bloques_x[i][j]+Divisiones_x - x_cir+Rad_cir*std::cos(Pi))){
                                        Est_Bloques[i][j]=Est_Bloques[i][j]-1;
                                        return Ang_cir+(Pi-Ang_cir)*2;                                        
                                    }
                                    else{
                                        Est_Bloques[i][j]=Est_Bloques[i][j]-1;
                                        return Ang_cir-(Ang_cir-(Pi/2))*2;
                                    }
                                }
                                if(std::cos(Ang_cir) > 0 && std::sin(Ang_cir) > 0){
                                    if(abs(Bloques_y[i][j] - y_cir+Rad_cir*std::sin(Pi/2)) < abs(Bloques_x[i][j] - x_cir+Rad_cir*std::cos(0))){
                                        Est_Bloques[i][j]=Est_Bloques[i][j]-1;
                                        return Ang_cir-(Ang_cir)*2;                                        
                                    }
                                    else{
                                        Est_Bloques[i][j]=Est_Bloques[i][j]-1;
                                        return Ang_cir+((Pi/2)-Ang_cir)*2;
                                    }
                                }
                                if(std::cos(Ang_cir) > 0 && std::sin(Ang_cir) < 0){
                                    if(abs(Bloques_y[i][j]+Divisiones_y - y_cir+Rad_cir*std::sin(3*Pi/2)) < abs(Bloques_x[i][j] - x_cir+Rad_cir*std::cos(0))){
                                        Est_Bloques[i][j]=Est_Bloques[i][j]-1;
                                        return Ang_cir+((2*Pi)-Ang_cir)*2;                                        
                                    }
                                    else{
                                        Est_Bloques[i][j]=Est_Bloques[i][j]-1;
                                        return Ang_cir-(Ang_cir-(3*Pi/2))*2;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return Ang_cir;
        }
    void DibujarGameOver(int vidas) {
        if (vidas <= 0) {
            glDisable(GL_TEXTURE_2D);

            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glColor4f(0.0f, 0.0f, 0.0f, 0.75f);
            glBegin(GL_QUADS);
                glVertex2f(-0.75f, -0.25f);
                glVertex2f( 0.75f, -0.25f);
                glVertex2f( 0.75f,  0.25f);
                glVertex2f(-0.75f,  0.25f);
            glEnd();

            glColor3f(1.0f, 0.0f, 0.5f);
            glLineWidth(3.0f);
            glBegin(GL_LINE_LOOP);
                glVertex2f(-0.75f, -0.25f);
                glVertex2f( 0.75f, -0.25f);
                glVertex2f( 0.75f,  0.25f);
                glVertex2f(-0.75f,  0.25f);
            glEnd();

            std::string mensaje = "GAME OVER";
            glColor3f(0.0f, 1.0f, 1.0f);
            glLineWidth(4.0f);

            glPushMatrix();
                glTranslatef(-0.56f, -0.06f, 0.0f);
                glScalef(0.0013f, 0.0016f, 1.0f); 

                for (char c : mensaje) {
                    glutStrokeCharacter(GLUT_STROKE_ROMAN, c);
                }
            glPopMatrix();

            glLineWidth(1.0f);
        }
    }

};Juego Juego_1;

class Pantalla{
    private:
        int ancho, alto, canales;
        ma_engine motor;
        ma_sound musicaFondo;
        bool inicializado = false;
    public:
    void cargarFondo(const char* rutaArchivo) {
        stbi_set_flip_vertically_on_load(true); 
        unsigned char* datos = stbi_load(rutaArchivo, &ancho, &alto, &canales, 0);

        if (datos) {
            glGenTextures(1, &texturaFondo);
            glBindTexture(GL_TEXTURE_2D, texturaFondo);

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

            GLenum formato = (canales == 4) ? GL_RGBA : GL_RGB;
            glTexImage2D(GL_TEXTURE_2D, 0, formato, ancho, alto, 0, formato, GL_UNSIGNED_BYTE, datos);

            stbi_image_free(datos);
        }
    }
    void Pantalla_DibujarFondo() {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texturaFondo);
        glColor3f(1.0f, 1.0f, 1.0f);

        
        glBegin(GL_QUADS);
            glTexCoord2f(0.0f, 0.0f); glVertex2f(-1.0f, -1.0f);
            glTexCoord2f(1.0f, 0.0f); glVertex2f( 1.0f, -1.0f);
            glTexCoord2f(1.0f, 1.0f); glVertex2f( 1.0f,  1.0f);
            glTexCoord2f(0.0f, 1.0f); glVertex2f(-1.0f,  1.0f);
        glEnd();

        glDisable(GL_TEXTURE_2D);
    }
        void iniciarMusica(const char* rutaArchivo) {
            if (ma_engine_init(NULL, &motor) == MA_SUCCESS) {
                if (ma_sound_init_from_file(&motor, rutaArchivo, 0, NULL, NULL, &musicaFondo) == MA_SUCCESS) {
                    ma_sound_set_looping(&musicaFondo, MA_TRUE);
                    ma_sound_set_volume(&musicaFondo, 0.5f); 
                    ma_sound_start(&musicaFondo);
                    inicializado = true;
                } else {
                    std::cout << "Error: No se pudo cargar el audio " << rutaArchivo << std::endl;
                }
            }
        }

    void Dibujar_Interfaz(int puntos, int vidas) {
        glDisable(GL_TEXTURE_2D);

        glColor3f(0.0f, 1.0f, 1.0f);
        std::string textoPuntos = "PUNTOS: " + std::to_string(puntos);
        glRasterPos2f(0.45f, 0.88f);
        for (char c : textoPuntos) {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c); 
        }


        glColor3f(1.0f, 0.0f, 0.8f);
        std::string textoVidas = "VIDAS: " + std::to_string(vidas);
        glRasterPos2f(-0.80f,-0.92f);
        for (char c : textoVidas) {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c); 
        }
    }
};Pantalla Pantalla_1;


void Mostar(){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    Pantalla_1.Pantalla_DibujarFondo();
    Juego_1.Dibujar_Limites();
    Juego_1.Dibujar_Platadorma();
    Juego_1.Dibujar_Bloques();
    Esfera.Dibujar_Circulo();
    Pantalla_1.Dibujar_Interfaz(Juego_1.Reg_Puntos(),Juego_1.Reg_Vidas());
    Juego_1.DibujarGameOver(Juego_1.Reg_Vidas());  
    glFlush();
    glutSwapBuffers();
}

void Actualizar(){
    float Ang_Anterior=Esfera.Reg_Ang();
    if(Juego_1.Reg_Ini_Jueg() == 1){
        Juego_1.Act_Tiem();
        for(int i=0;i<600;i++){
            Esfera.Mover(0.000022);
            Esfera.Act_Ang(Juego_1.Colision_Bloques(Esfera.Reg_Pos_x(),Esfera.Reg_Pos_y(),Esfera.Reg_Ang(),Esfera.Reg_radio()));
            Esfera.Act_Ang(Juego_1.Colision_Plataforma(Esfera.Reg_Pos_x(),Esfera.Reg_Pos_y(),Esfera.Reg_Ang(),Esfera.Reg_radio()));
            Esfera.Act_Ang(Juego_1.Comp_Lim(Esfera.Reg_Pos_x(),Esfera.Reg_Pos_y(),Esfera.Reg_Ang(),Esfera.Reg_radio()));
            if(Juego_1.Reg_Ini_Jueg()==0){
                Esfera.Rein_Vel();
                Esfera.Reiniciar_Circulo();
                glutPostRedisplay();
                break;
            }
            if(Ang_Anterior != Esfera.Reg_Ang()){
                Esfera.Increm_Vel();
                Ang_Anterior=Esfera.Reg_Ang();
            }
            glutPostRedisplay();
        }
    }
}

void Teclado(unsigned char Tecla,int x,int y){
    if(Juego_1.Reg_Ini_Jueg() == 0 && Juego_1.Reg_Vidas() > 0){
        Esfera.Act_Ang(-1*(((float)rand()/RAND_MAX)*(Pi-((2*Pi)/10))+Pi/10));
        Juego_1.Iniciar_Juego();
        if(Tecla=='a'){Juego_1.Mover_Plataforma(-0.01);}
        if(Tecla=='d'){Juego_1.Mover_Plataforma( 0.01);}
    }
    else{
        if(Tecla=='a'){Juego_1.Mover_Plataforma(-0.01);}
        if(Tecla=='d'){Juego_1.Mover_Plataforma( 0.01);}
        glutPostRedisplay();
    }
}


int main(int argc,char* argv[]){
    std::srand(std::time(nullptr));
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_ALPHA);
    glutInitWindowSize(Ancho,Alto);
    glutCreateWindow("");
    Pantalla_1.cargarFondo("Fondo.png");
    Pantalla_1.iniciarMusica("Marvel83 - Roller Coaster.mp3");
    Juego_1.Inicialzar_Bloques();
    glutIdleFunc(Actualizar);
    glutDisplayFunc(Mostar);
    glutKeyboardFunc(Teclado);
    glClearColor(0.3,0.3,0.3,0);
    glutMainLoop();
    return 0;

}
#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <time.h>

#define FILAS 10
#define COLUMNAS 10
#define MAX_ENEMIGOS 5

enum Estado {MENU, JUEGO, INSTRUCCIONES, SALIR};

typedef struct{
    int x;
    int y;
    int trofeos;
} Enemigo;

void mostrarMapa(char mapa[FILAS][COLUMNAS]){

    printf("\n");
    for(int i=0;i<FILAS;i++){
        for(int j=0;j<COLUMNAS;j++){
            printf("%c ", mapa[i][j]);
        }
        printf("\n");
    }
}

void colocarTrofeo(char mapa[FILAS][COLUMNAS]){

    int x,y;

    do{
        x = rand()%FILAS;
        y = rand()%COLUMNAS;
    }while(mapa[x][y] != ' ');

    mapa[x][y] = 'T';
}

void moverEnemigos(char mapa[FILAS][COLUMNAS], Enemigo enemigos[], int *numEnemigos, int jugadorX, int jugadorY){

    for(int i=0;i<*numEnemigos;i++){

        int nuevaX = enemigos[i].x;
        int nuevaY = enemigos[i].y;

        if(enemigos[i].x < jugadorX) nuevaX++;
        else if(enemigos[i].x > jugadorX) nuevaX--;

        if(enemigos[i].y < jugadorY) nuevaY++;
        else if(enemigos[i].y > jugadorY) nuevaY--;

        if(mapa[nuevaX][nuevaY] != '#'){

            if(mapa[nuevaX][nuevaY] == 'T'){

                enemigos[i].trofeos++;

                colocarTrofeo(mapa);

                if(enemigos[i].trofeos == 2 && *numEnemigos < MAX_ENEMIGOS){

                    enemigos[*numEnemigos].x = FILAS-2;
                    enemigos[*numEnemigos].y = COLUMNAS-2;
                    enemigos[*numEnemigos].trofeos = 0;

                    mapa[FILAS-2][COLUMNAS-2] = 'E';

                    (*numEnemigos)++;

                    enemigos[i].trofeos = 0;
                }
            }

            mapa[enemigos[i].x][enemigos[i].y] = ' ';

            enemigos[i].x = nuevaX;
            enemigos[i].y = nuevaY;

            mapa[enemigos[i].x][enemigos[i].y] = 'E';
        }
    }
}

void guardarJuego(int x,int y,int trofeos){

    FILE *f = fopen("save.txt","w");

    if(f!=NULL){
        fprintf(f,"%d %d %d",x,y,trofeos);
        fclose(f);
    }
}

void cargarJuego(int *x,int *y,int *trofeos){

    FILE *f = fopen("save.txt","r");

    if(f!=NULL){
        fscanf(f,"%d %d %d",x,y,trofeos);
        fclose(f);
    }
}

int main(){

    srand(time(NULL));

    enum Estado estado = MENU;

    char mapa[FILAS][COLUMNAS] = {
        {'#','#','#','#','#','#','#','#','#','#'},
        {'#','P',' ',' ','#',' ',' ',' ',' ','#'},
        {'#',' ','#',' ','#',' ','#','#',' ','#'},
        {'#',' ','#',' ',' ',' ',' ','#',' ','#'},
        {'#',' ','#','#','#','#',' ','#',' ','#'},
        {'#',' ',' ',' ',' ','#',' ',' ',' ','#'},
        {'#','#','#','#',' ','#','#','#',' ','#'},
        {'#',' ',' ','#',' ',' ',' ','#',' ','#'},
        {'#',' ',' ',' ',' ','#',' ',' ',' ','#'},
        {'#','#','#','#','#','#','#','#','#','#'}
    };

    int jugadorX = 1;
    int jugadorY = 1;

    int trofeos = 0;
    int choques = 0;

    Enemigo enemigos[MAX_ENEMIGOS];

    int numEnemigos = 1;

    enemigos[0].x = FILAS-2;
    enemigos[0].y = COLUMNAS-2;
    enemigos[0].trofeos = 0;

    mapa[FILAS-2][COLUMNAS-2] = 'E';

    colocarTrofeo(mapa);

    char tecla;

    while(estado != SALIR){

        switch(estado){

            case MENU:

                system("cls");

                printf("\n=== MENU ===\n");
                printf("1. Jugar\n");
                printf("2. Instrucciones\n");
                printf("3. Salir\n");

                tecla = getch();

                if(tecla=='1')
                    estado = JUEGO;

                else if(tecla=='2')
                    estado = INSTRUCCIONES;

                else if(tecla=='3')
                    estado = SALIR;

            break;


            case INSTRUCCIONES:

                system("cls");

                printf("\n=== INSTRUCCIONES ===\n");
                printf("W = Arriba\n");
                printf("S = Abajo\n");
                printf("A = Izquierda\n");
                printf("D = Derecha\n");
                printf("P = Pausa\n");
                printf("\nPresiona una tecla");

                getch();

                estado = MENU;

            break;


            case JUEGO:

                system("cls");

                mostrarMapa(mapa);

                printf("\nPOSICION: X=%d Y=%d", jugadorX, jugadorY);
                printf("\nTROFEOS: %d", trofeos);
                printf("\nENEMIGOS: %d\n", numEnemigos);

                tecla = getch();

                if(tecla=='p' || tecla=='P'){

                    printf("\nPAUSA: [G]uardar  [C]argar  [R]esumir");

                    char op = getch();

                    if(op=='g' || op=='G')
                        guardarJuego(jugadorX,jugadorY,trofeos);

                    if(op=='c' || op=='C'){
                        cargarJuego(&jugadorX,&jugadorY,&trofeos);
                    }

                    break;
                }

                int nuevaX = jugadorX;
                int nuevaY = jugadorY;

                if(tecla=='w' || tecla=='W') nuevaX--;
                if(tecla=='s' || tecla=='S') nuevaX++;
                if(tecla=='a' || tecla=='A') nuevaY--;
                if(tecla=='d' || tecla=='D') nuevaY++;

                if(mapa[nuevaX][nuevaY] == '#'){
                    choques++;
                }

                else{

                    if(mapa[nuevaX][nuevaY] == 'T'){
                        trofeos++;
                        colocarTrofeo(mapa);
                    }

                    mapa[jugadorX][jugadorY] = ' ';

                    jugadorX = nuevaX;
                    jugadorY = nuevaY;

                    mapa[jugadorX][jugadorY] = 'P';
                }

                moverEnemigos(mapa,enemigos,&numEnemigos,jugadorX,jugadorY);

            break;
        }
    }

    printf("\nJuego terminado\n");

    return 0;
}
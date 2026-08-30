/**
*
* TITULO: BUSCAMINAS ENDOGENO
* VERSION: V1.0
* AUTOR: MIGUEL MARQUEZ
* LUGAR: CARACAS
* FECHA: 27-08-2026
*
**/
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define VECINOS 8

typedef struct{
	
	int condicionVictoria;
	int vecinosColumnas[VECINOS];
	int vecinosFilas[VECINOS];
	int **arrTablero;
	char **arrVisible;
	int terminarBucle;
	//int vecinos= 8;
	int reveladas;
	int columnas;
	int filas;
	int minas;
	
}Tablero;

int **crearTablero(int f, int c);
char **crearVisible(int f, int c);
void inicializarTableros(Tablero *t, int f, int c);
void revelar(Tablero *t);
void generarMinasAleatorias(Tablero *t, int f, int c);
void revelarCascada(Tablero *t, int f, int c);
void calcularPistas(Tablero *t);
int contarVecinos(Tablero *t, int f, int c);
void marcar(Tablero *t);
void mostrarTablero(Tablero *t, int suiche);
void destruirTablero(Tablero *t);

int main(){

        srand(time(NULL)); //inicializar la semilla
		
	Tablero esteTablero;
	int niveles, opcion;
	
	int vf[VECINOS]= {-1, -1, 0, 1, 1, 1, 0, -1};
	int vc[VECINOS]= {0, 1, 1, 1, 0, -1, -1, -1};
	
	for(int i=0; i<VECINOS; i++){
	
	      esteTablero.vecinosFilas[i]= vf[i];
	      esteTablero.vecinosColumnas[i]= vc[i];
	
	}//end_for
      
	esteTablero.reveladas= 0;
	esteTablero.terminarBucle= 0;
	
	printf("\n\nBUSCAMINAS DE BAJOS RECURSOS V1.0\n");

	printf("\n------------------\n"
		 "#    NIVELES     #\n"
           "------------------\n"
           "# 1. Facil       #\n"
           "# 2. Medio       #\n"
           "# 3. Dificil     #\n"
           "------------------\n");
	printf("\nintroduzca su opcion: ");
	int aux= scanf("%d", &niveles);
	

	switch(niveles){
  
		case 1:
			esteTablero.filas= 8;
			esteTablero.columnas= 8;
			esteTablero.minas= 10;
			
			break;
		case 2:
			esteTablero.filas= 12;
			esteTablero.columnas= 12;
			esteTablero.minas= 25;
			
			break;
		case 3:
			esteTablero.filas= 16;
			esteTablero.columnas= 16;
			esteTablero.minas= 60;
		
			break;
		default:
			printf("\nerror! la opcion no existe\n");
			if((niveles <= 0 || niveles >=4) || aux != 1)
			return 0;
  
	}//end_switch
	
	esteTablero.condicionVictoria= (esteTablero.filas * esteTablero.columnas - esteTablero.minas);
	
	esteTablero.arrTablero= crearTablero(esteTablero.filas, esteTablero.columnas);
	esteTablero.arrVisible= crearVisible(esteTablero.filas, esteTablero.columnas);
	
	inicializarTableros(&esteTablero, esteTablero.filas, esteTablero.columnas);
	
	do{
	
	        mostrarTablero(&esteTablero, 1);
	      
	        printf("\n\nOPCIONES:\n\n"
	               "1. Revelar\n"
	               "2. Marcar/Desmarcar\n"
	               "3. Salir"
	               );
	        printf("\n\nintroduzca su opcion: ");
	        aux= scanf("%d", &opcion);
		
		switch(opcion){
			
			case 1:
				revelar(&esteTablero);
				break;
			case 2:
				marcar(&esteTablero);
				break;
				
			case 3:
			        esteTablero.terminarBucle= -1;    
			        break;
			      
			default: 
				printf("\nerror! la opcion no existe\n");
				if((opcion <= 0 || opcion >=4) || aux != 1)
					return 0;
			
		}//end_switch
		
	}while(esteTablero.terminarBucle != -1 && esteTablero.reveladas != esteTablero.condicionVictoria);//end_while
	
	destruirTablero(&esteTablero);//destruir memoria reservada
	return 0;
}//end_main

//matriz del tablero base del buscaminas
int **crearTablero(int f, int c){
	
	int **matrizTablero= (int **)malloc(f * sizeof(int *));
	
	for(int i=0; i<f; i++){
		
		matrizTablero[i]= (int *)malloc(c * sizeof(int));
		
	}//end_for
	
	return matrizTablero;
}//end_crearTablero

//matriz para ocultar el tablero
char **crearVisible(int f, int c){
	
	char **matrizVisible= (char **)malloc(f * sizeof(char *));
	
	for(int i=0; i<f; i++){
		
		matrizVisible[i]= (char *)malloc(c * sizeof(char));
		
	}//end_for
	
	return matrizVisible;
}//end_crearTablero

void inicializarTableros(Tablero *t, int f, int c){
	
	for(int i=0; i<f; i++){
		for(int j=0; j<c; j++){
			
			t->arrTablero[i][j]= 0;   //inicializacion
			t->arrVisible[i][j]= '#'; //inicializacion
			
		}//end_for
	}//end_for
	
}//end_inicializarTablero

void revelar(Tablero *t){

        int f, c;
	
	printf("\npor favor introduzca las coordenadas para la fila: ");
		  scanf("%d", &f);
		  printf("por favor introduzca las coordenadas para la columna: ");
		  scanf("%d", &c);
	
		  if((f >= 0 && c>= 0) && (f < t->filas && c < t->columnas)){//control de coordenadas

			 if(t->reveladas == 0){//PRIMER CLICK SEGURO

                        	generarMinasAleatorias(t, f, c);
                        	calcularPistas(t);
                         
			 }//end_if

			
			  if(t->arrTablero[f][c] != -1  && t->reveladas != t->condicionVictoria){

	  			  revelarCascada(t, f, c);
		                
		                  if(t->reveladas == t->condicionVictoria ){
			                  printf("\n¡HAS GANADO!\n");
			                  t->terminarBucle = 1;
			          }//end_if
		                  
			  }else if(t->arrTablero[f][c] == -1) {
			  
			          t->terminarBucle= -1;//terminar bucle principal
				  printf("\nBOOM!!! Game Over\n\n");
				  mostrarTablero(t, 0);
				  printf("\n\nProgramado por Miguel A. Marquez O. En Caracas. En agosto del 2026.\n");
			
			  }//end_if
		
		  }else
			  printf("\nlas coordenadas no estan dentro del rango del tablero!\n");
	
}//end_revelar

void revelarCascada(Tablero *t, int f, int c){

        //int vF[VECINOS]= {-1, -1, 0, 1, 1, 1, 0, -1};
	//int vC[VECINOS]= {0, 1, 1, 1, 0, -1, -1, -1};
	
	if((f < 0 || c < 0) || (f >= t->filas || c >= t->columnas) || t->arrVisible[f][c] != '#' || t->arrTablero[f][c] == -1 ){
		
		return;// caso base
		
	}else if(t->arrTablero[f][c] > 0){
		
		t->arrVisible[f][c] = '0' + t->arrTablero[f][c]; 
		t->reveladas++;
		return;
		
	}else if(t->arrTablero[f][c] == 0){
		
		t->arrVisible[f][c] = '0' + t->arrTablero[f][c];
		t->reveladas++;
		
		for(int i=0; i<VECINOS; i++){// caso recursivo
			
				revelarCascada(t, f + t->vecinosFilas[i], c + t->vecinosColumnas[i]);
				
			}//end_for
	}//end_if

}//end_revelarCascada

void generarMinasAleatorias(Tablero *t, int f, int c){
//#

    int cont= 1;
	int esVecina;

	//int vecF[VECINOS]= {-1, -1, 0, 1, 1, 1, 0, -1};
        //int vecC[VECINOS]= {0, 1, 1, 1, 0, -1, -1, -1};

	int filasR, columnasR;

	while(cont <= t->minas){

            	filasR= rand() % t->filas; // Número entre 0 y 4
            	columnasR= rand() % t->columnas;// Número entre 0 y 4
            	esVecina = 0;

		if(filasR != f || columnasR != c){

			for(int i=0; i<VECINOS; i++){
	
			  if((f + t->vecinosFilas[i] >= 0) && (c + t->vecinosColumnas[i] >= 0) && (f + t->vecinosFilas[i] < t->filas) && (c + t->vecinosColumnas[i] < t->columnas)){


				if((f+t->vecinosFilas[i]) == filasR && (c+t->vecinosColumnas[i]) == columnasR){
					esVecina= 1;
					i= VECINOS;//break
				}//end_if
			
			 }//end_if

			}//end_for

            		if(t->arrTablero[filasR][columnasR] == 0 && esVecina == 0){

            			t->arrTablero[filasR][columnasR]= -1;
                		cont++;

           		}//end_if

		}//end_if

		esVecina= 0;

	}//end_while

//#
}//end_generarMinasAleatorias

void calcularPistas(Tablero *t){

        for(int f= 0; f<t->filas; f++){
		for(int c= 0; c<t->columnas; c++){
			
			if(t->arrTablero[f][c] != -1)
			
				t->arrTablero[f][c]= contarVecinos(t, f, c);
			//else
			//	t->crearTablero[f][c]= -1;//esta demas eliminar
			
		}//end_for
	}//end_for

}//end_calcularPistas

int contarVecinos(Tablero *t, int f, int c){

	//int vecF[VECINOS]= {-1, -1, 0, 1, 1, 1, 0, -1};
	//int vecC[VECINOS]= {0, 1, 1, 1, 0, -1, -1, -1};

	int contMinas= 0;

	for(int i= 0; i<VECINOS; i++){

		if((f + t->vecinosFilas[i] >= 0) && (c + t->vecinosColumnas[i] >= 0) && (f + t->vecinosFilas[i] < t->filas) && (c + t->vecinosColumnas[i] < t->columnas)){

			if( t->arrTablero[f +  t->vecinosFilas[i]][c +  t->vecinosColumnas[i]] == -1){

				contMinas++;

			}//end_if

		}//end_if

	}//end_for

	return contMinas;

}//end_contarVencinos

void marcar(Tablero *t){

        int f, c;

        printf("\npor favor introduzca las coordenadas para la fila: ");
	scanf("%d", &f);
	printf("por favor introduzca las coordenadas para la columna: ");
	scanf("%d", &c);
		  
	if((f >= 0 && c >= 0) && (f < t->filas && c < t->columnas)){
		  
	        if(t->arrVisible[f][c] == '#'){
		  
		        t->arrVisible[f][c] = 'F';
		  
		}else if(t->arrVisible[f][c] == 'F'){
		    
		        t->arrVisible[f][c] = '#';
		          
		}//end_if
		  
        }else
	        printf("\nlas coordenadas no estan dentro del rango del tablero!\n");
      
}//end_marcar

void mostrarTablero(Tablero *t, int suiche){

        printf("\n\n");
	printf(" ");
	for(int i=0; i<t->columnas; i++)
		printf("\t%d", i);
	
	printf("\n\n\n\n");
	for(int f=0; f<t->filas; f++){
		printf("%d\t", f);

		for(int c=0; c<t->columnas; c++){
		
		        if(suiche == 1){
			        printf("%c\t", t->arrVisible[f][c]);
			}else{
			        if(t->arrTablero[f][c] != -1)
			                printf("%d\t", t->arrTablero[f][c]);
			        else
			                printf("%c\t", '*');
			}//end_if

		}//end_for
		printf("\n\n");
	}//end_for

}//end_mostrarTablero

 void destruirTablero(Tablero *t){
 
        for(int i=0; i<t->filas; i++){
          
            free(t->arrTablero[i]);
            free(t->arrVisible[i]);
          
        }//end_for
 
        free(t->arrTablero);
        free(t->arrVisible);
 
        t->arrTablero= NULL;
	t->arrVisible= NULL;
 
 }//destruirTablero





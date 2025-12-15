#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>
#include <dirent.h>
#include <errno.h>

#define ARRIBA     72
#define ABAJO      80

struct va{
    int i;
    int j;
    int k;
};
struct todo{
    struct va te;
    FILE *f1;
    int r;
    int m;
    int o;
    int w;
    char c;
    float res;
} t;

float de(float *,int );
void det();
void inv();
void hist();
void bor();

void titulo(){
       t.r=0;
       DIR* dir = opendir("res");
       if(!dir) mkdir("res", 0777);
       if(fopen("res/titulo.txt","r")==NULL){
            t.f1=fopen("res/titulo.txt","w");
            if(t.f1==NULL){
                t.r=-1;
                return;
            }
            fprintf(t.f1,"Proyecto de\n\n\n*   *     *    ***** ***   *****  ***  *****  ***\n** **    * *     *   *  *    *   *   * *     *\n* * *   *****    *   ***     *   *     ***    **\n*   *  *     *   *   *  *    *   *   * *        *\n*   * *       *  *   *   * *****  ***  ***** ***\n\n\nPor:\n\t*Morales Hurtado David Xchel\n");
            fclose(t.f1);
       }
       if(fopen("res/menu.txt","r")==NULL){
            t.f1=fopen("res/menu.txt","w");
            if(t.f1==NULL){
                t.r=-1;
                return;
            }
            fprintf(t.f1,"    Menu de juego:\n\n	1. Sacar el determinante\n\n	2. Sacar la matriz inversa\n\n	3. Cargar historial\n\n	4. Borrar historial\n\n	5. Salir\n\n -selecciona la opcion con su numero o con 'w' y 's'\n -presiona la barra espaciadora para continuar\n");
            fclose(t.f1);
       }
	if(t.r!=-1){
	   t.f1=fopen("res/titulo.txt","r");
	   for(t.te.i=0;t.te.i<7;t.te.i++){
            while(feof(t.f1)==0){
                    printf("%c", fgetc(t.f1));
            }
            usleep(200000);
            rewind(t.f1);
            system("clear");
            while(feof(t.f1)==0){
                    t.c=fgetc(t.f1);
                    if(t.c!='*')
                        printf("%c", t.c);
                    else
                        printf("-");
            }
            usleep(200000);
            rewind(t.f1);
            system("clear");
	   }
       fclose(t.f1);
	   if(fopen("res/hist.txt","r")==NULL){
            fopen("res/hist.txt","w");
            if(fopen("res/hist.txt","w")==NULL){
                t.r=-1;
                return;
            }

       }
	   if(fopen("res/h.txt","r")==NULL){
             t.f1=fopen("res/h.txt","w");
             if(t.f1==NULL){
                t.r=-1;
                return;
             }
             fprintf(t.f1,"%d %d",t.r,t.w);
             fclose(t.f1);
       }
       t.f1=fopen("res/h.txt","r");
       fscanf(t.f1,"%d %d",&t.r,&t.w);
       fclose(t.f1);
       return;
	}
}
void menu(){
        t.o=1;
        t.f1=fopen("res/menu.txt","r");
        while(1){
            t.te.i=0;
            system("clear");
            while(feof(t.f1)==0){
                t.c=fgetc(t.f1);
                    if(t.c=='\t'){
                        t.te.i++;
                        if(t.te.i==t.o)
                            printf("\t*");
                        else
                            printf("%c", t.c);
                    }
                    else
                        printf("%c", t.c);
            }
            fflush(stdin);
            t.c=getchar();
            switch(t.c){
                case 'w':
                case ARRIBA:
                    if(t.o>1)
                        t.o--;
                    break;
                case 's':
                case ABAJO:
                    if(t.o<5)
                        t.o++;
                    break;
                case '1':
                    det();
                    break;
                case '2':
                    inv();
                    break;
                case '3':
                    hist();
                    break;
                case '4':
                    bor();
                    break;
                case '5':
                    return;
                case ' ':
                    fclose(t.f1);
                    switch(t.o){
                        case 1:
                            det();
                            break;
                        case 2:
                            inv();
                            break;
                        case 3:
                            hist();
                            break;
                        case 4:
                            bor();
                            break;
                        case 5:
                            return;
                    }
                    t.f1=fopen("res/menu.txt","r");
                    t.o=1;
                    break;
            }
            rewind(t.f1);
        }
}
float de(float *mt,int n){
    float re=0;
    int a,b,p;
    if(n>2){
        float met[n-1][n-1];
        for(a=0;a<n;a++){
            for(b=0;b<n-1;b++){
                for(p=0;p<n-1;p++){
                    if(p<a){
                        met[b][p]=*(mt+b*n+p);
                    }
                    else{
                        met[b][p]=*(mt+b*n+p+1);
                    }
                }
            }
            re=re+(-(a%2)*2+1)*(*(mt+n*(n-1)+a))*de(&met[0][0],n-1);
        }
        return re;
    }
    else{
        if(n==2)
            return (*mt)*(*(mt+3))-(*(mt+2))*(*(mt+1));
        else
            return *mt;
    }
}
void det(){
    system("clear");
    printf("Ingresa el tamano de la matriz nxn (un numero mayor a 0): ");
    scanf("%d", &t.m);
    system("clear");
    printf("Ingresa la matriz %dx%d:\n\n",t.m,t.m);
    float mat[t.m][t.m];
    for(t.te.i=0;t.te.i<t.m;t.te.i++){
        for(t.te.j=0;t.te.j<t.m;t.te.j++){
            scanf("%f",&mat[t.te.i][t.te.j]);
        }
    }
    system("clear");
    for(t.te.i=0;t.te.i<t.m;t.te.i++){
        for(t.te.j=0;t.te.j<t.m;t.te.j++){
            printf("%.2f\t",mat[t.te.i][t.te.j]);
        }
        printf("\n\n");
    }
    getchar();
    t.res=de(&mat[0][0],t.m);
    system("clear");
    printf("El determinante de la matriz:\n");
    for(t.te.i=0;t.te.i<t.m;t.te.i++){
        for(t.te.j=0;t.te.j<t.m;t.te.j++){
            printf("%.2f\t",mat[t.te.i][t.te.j]);
        }
        printf("\n\n");
    }
    printf("Es: %.2f\n\n", t.res);
    t.r++;
    if(t.m>t.w)
        t.w=t.m;
    t.f1=fopen("res/h.txt","w");
    fprintf(t.f1,"%d %d ",t.r,t.w);
    fclose(t.f1);
    t.f1=fopen("res/hist.txt","a");
    fprintf(t.f1,"*%d %d ",t.m,1);
    for(t.te.i=0;t.te.i<t.m;t.te.i++){
        for(t.te.j=0;t.te.j<t.m;t.te.j++){
            fprintf(t.f1,"%f ",mat[t.te.i][t.te.j]);
        }
    }
    fprintf(t.f1,"%f",t.res);
    fclose(t.f1);
    getchar();
    return;
}
void inv(){
    system("clear");
    printf("Ingresa el tamano de la matriz nxn (un numero mayor a 0): ");
    scanf("%d", &t.m);
    system("clear");
    printf("Ingresa la matriz %dx%d:\n\n",t.m,t.m);
    float mat[t.m][t.m],met[t.m][t.m],mt[t.m][t.m];
    for(t.te.i=0;t.te.i<t.m;t.te.i++){
        for(t.te.j=0;t.te.j<t.m;t.te.j++){
            if(t.te.i==t.te.j){
                met[t.te.i][t.te.j]=1;
            }
            else{
                met[t.te.i][t.te.j]=0;
            }
            scanf("%f", &mat[t.te.i][t.te.j]);
            mt[t.te.i][t.te.j]=mat[t.te.i][t.te.j];
        }
    }
    system("clear");
    for(t.te.i=0;t.te.i<t.m;t.te.i++){
        for(t.te.j=0;t.te.j<t.m;t.te.j++){
            printf("%.2f\t",mat[t.te.i][t.te.j]);
        }
        printf("\n\n");
    }
    getchar();
    for(t.te.i=0;t.te.i<t.m;t.te.i++){
        for(t.te.j=0;t.te.j<t.m;t.te.j++){
            t.res=mat[t.te.j][t.te.i];
            for(t.te.k=0;t.te.k<t.m;t.te.k++){
                if(t.te.j!=t.te.i){
                    met[t.te.j][t.te.k]=met[t.te.j][t.te.k]*mat[t.te.i][t.te.i]-met[t.te.i][t.te.k]*t.res;
                    mat[t.te.j][t.te.k]=mat[t.te.j][t.te.k]*mat[t.te.i][t.te.i]-mat[t.te.i][t.te.k]*t.res;
                }
            }
        }
    }
    t.te.k=0;
    for(t.te.i=0;t.te.i<t.m;t.te.i++){
        if(mat[t.te.i][t.te.i]!=0){
            t.res=mat[t.te.i][t.te.i];
            for(t.te.j=0;t.te.j<t.m;t.te.j++){
                met[t.te.i][t.te.j]=met[t.te.i][t.te.j]/t.res;
            }
        }
        else{
            t.te.k=1;
            break;
        }
    }
    system("clear");
    if(t.te.k==0){
        printf("La inversa de la matriz:\n\n");
        for(t.te.i=0;t.te.i<t.m;t.te.i++){
            for(t.te.j=0;t.te.j<t.m;t.te.j++){
                printf("%.2f\t",mt[t.te.i][t.te.j]);
            }
            printf("\n\n");
        }
        printf("\nEs:\n\n");
        for(t.te.i=0;t.te.i<t.m;t.te.i++){
            for(t.te.j=0;t.te.j<t.m;t.te.j++){
                printf("%.2f\t",met[t.te.i][t.te.j]);
            }
            printf("\n\n");
        }
        getchar();
        t.r++;
        if(t.m>t.w)
            t.w=t.m;
        t.f1=fopen("res/h.txt","w");
        fprintf(t.f1,"%d %d ",t.r,t.w);
        fclose(t.f1);
        t.f1=fopen("res/hist.txt","a");
        fprintf(t.f1,"*%d %d ",t.m,2);
        for(t.te.i=0;t.te.i<t.m;t.te.i++){
            for(t.te.j=0;t.te.j<t.m;t.te.j++){
                fprintf(t.f1,"%f %f ",mt[t.te.i][t.te.j],met[t.te.i][t.te.j]);
            }
        }
        fclose(t.f1);
    }
    else{
        printf("\n\nLa matriz no puede ser invertida\n\n");
        getchar();
    }
    return;

}
void hist(){
     float mat[t.w][t.w],met[t.w][t.w];
     if(t.r!=0){
        t.te.k=t.r;
        while(1){
            t.te.j=0;
            system("clear");
            printf("Entry number: %d\n\n",t.te.k);
            t.f1=fopen("res/hist.txt","r");
            while(feof(t.f1)==0){
                if(fgetc(t.f1)=='*'){
                    t.te.j++;
                    if(t.te.j==t.te.k){
                        break;
                    }
                }
            }
            fscanf(t.f1,"%d %d ",&t.m,&t.o);
            if(t.o==1){
                printf("Matriz inicial:\n\n");
                for(t.te.i=0;t.te.i<t.m;t.te.i++){
                    for(t.te.j=0;t.te.j<t.m;t.te.j++){
                        fscanf(t.f1,"%f ",&mat[t.te.i][t.te.j]);
                        printf("%10.2f\t",mat[t.te.i][t.te.j]);
                    }
                    printf("\n\n");
                }
                fscanf(t.f1,"%f",&t.res);
                printf("Determinante: %.2f\n\n",t.res);
            }
            else{
                printf("Matriz inicial:\n\n");
                for(t.te.i=0;t.te.i<t.m;t.te.i++){
                    for(t.te.j=0;t.te.j<t.m;t.te.j++){
                        fscanf(t.f1,"%f %f ",&mat[t.te.i][t.te.j],&met[t.te.i][t.te.j]);
                        printf("%10.2f\t",mat[t.te.i][t.te.j]);
                    }
                    printf("\n\n");
                }
                printf("Matriz invertida:\n\n");
                for(t.te.i=0;t.te.i<t.m;t.te.i++){
                    for(t.te.j=0;t.te.j<t.m;t.te.j++){
                        printf("%10.2f\t",met[t.te.i][t.te.j]);
                    }
                    printf("\n\n");
                }
            }
            printf("Presiona las flechas arriba y abajo(o 'w' y 's')\npara navegar por el historial\nPresiona la barra espaciadora para regresar al menu\n");
            fflush(stdin);
            t.c=getchar();
            switch(t.c){
                case ARRIBA:
                    if(t.te.k>1)
                        t.te.k--;
                    else
                        t.te.k=t.r;
                    break;
                case ABAJO:
                    if(t.te.k<t.r)
                        t.te.k++;
                    else
                        t.te.k=1;
                    break;
                case 'w':
                    if(t.te.k>1)
                        t.te.k--;
                    else
                        t.te.k=t.r;
                    break;
                case 's':
                    if(t.te.k<t.r)
                        t.te.k++;
                    else
                        t.te.k=1;
                    break;
                case ' ':
                    fclose(t.f1);
                    return;
            }
            rewind(t.f1);
        }
     }
     else{
        system("clear");
        printf("\n\nEl historial esta vacio\n\n");
        getchar();
     }
     return;
}
void bor(){
    t.f1=fopen("res/hist.txt","w");
    fclose(t.f1);
    t.r=0;
    t.w=0;
    t.f1=fopen("res/h.txt","w");
    fprintf(t.f1,"%d %d",t.r,t.w);
    fclose(t.f1);
    system("clear");
    printf("\n\nHistorial borrado\n\n");
    getchar();
    return;
}

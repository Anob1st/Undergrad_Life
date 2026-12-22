#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define w 20
#define h 10

int x[200],y[200];
int len=3,fx,fy,over=0;



void start(){
    x[0]=10;y[0]=5;
    x[1]=9;y[1]=5;
    x[2]=8;y[2]=5;

    fx=rand()%18+1;
    fy=rand()%8+1;
}

void draw(){
    printf("\033[H\033[J");

    for(int i=0;i<h;i++){
        for(int j=0;j<w;j++){

            if(i==0||i==h-1||j==0||j==w-1)
                printf("#");

            else if(j==fx&&i==fy)
                printf("$");

            else{
                int found=0;

                for(int k=0;k<len;k++){
                    if(x[k]==j&&y[k]==i){
                        if(k==0) printf("@");
                        else printf("o");

                        found=1;
                        break;
                    }
                }

                if(found==0) printf(" ");
            }
        }
        printf("\n");
    }

    printf("score: %d\n",len-3);
    printf("wasd = move\n");
}



void move(char c){
    int nx=x[0],ny=y[0];

    if(c=='w') ny--;
    if(c=='s') ny++;
    if(c=='a') nx--;
    if(c=='d') nx++;

    if(nx==0||nx==w-1||ny==0||ny==h-1){
        over=1;
        return;
    }

    for(int i=len;i>0;i--){
        x[i]=x[i-1];
        y[i]=y[i-1];
    }

    x[0]=nx;
    y[0]=ny;

    if(nx==fx&&ny==fy){
        len++;
        fx=rand()%18+1;
        fy=rand()%8+1;
    }
}




int main(){
    srand(time(0));
    start();

    char c;

    while(over==0){
        draw();
        printf("enter move: ");
        scanf(" %c",&c);
        move(c);
    }

    draw();
    printf("game over! score: %d\n",len-3);

    return 0;
}

#include <stdio.h>
#include <stdlib.h>

int main(){    	
    
    int lampA;
    int lampB;
    int round;
    int switchi;

    scanf("%d",&round);

    for(int i = 0; i < 0; i++){
        scanf("%d",&switchi);

        if(switchi == 1 && lampA == 0){
            lampA = 1;
        }else lampA = 0;

        if(switchi == 2){
            if(lampA == 1){
                lampA = 0;
            }else lampA = 1;

            if(lampB == 1){
                lampB = 0;
            }else lampB = 1;
        }
    }

    printf("%d/n",lampA);
    printf("%d/n",lampB);

    return 0;
}

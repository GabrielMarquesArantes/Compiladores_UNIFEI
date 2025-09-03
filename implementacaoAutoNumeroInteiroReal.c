#include<stdio.h>
#include<string.h>

#define TAMANHO 100

void reconhece(char cadeia[TAMANHO]){
    int tam, i, estado=0;

    tam = strlen(cadeia);

    for(i=0; i<tam; i++){
        if(((cadeia[i]>=48) && (cadeia[i]<=57)) || (cadeia[i] == '.') || (cadeia[i] == '+') || (cadeia[i] == '-')){
            if(estado == 0){
                if(((cadeia[i]>=48) && (cadeia[i]<=57)) || (cadeia[i] == '+') || (cadeia[i] == '-')){
                    if((cadeia[i]>=48) && (cadeia[i]<=57))
                        estado = 2;
                    if((cadeia[i] == '+') || (cadeia[i] == '-'))
                        estado = 1;
                }
                else{
                    estado = 0;
                    break;
                }
            }
            else{
                 if(estado == 1){
                    if((cadeia[i]>=48) && (cadeia[i]<=57)){
                        estado = 2;
                    }
                    else{
                        estado = 0;
                        break;
                    }
                }else{
                    if(estado == 2){
                        if(((cadeia[i]>=48) && (cadeia[i]<=57)) || (cadeia[i] == '.')){
                            if((cadeia[i]>=48) && (cadeia[i]<=57))
                                estado = 2;
                            if(cadeia[i] == '.')
                                estado = 3;
                        }
                        else{
                            estado = 0;
                            break;
                        }
                    }else{
                        if(estado == 3){
                            if((cadeia[i]>=48) && (cadeia[i]<=57)){
                                estado = 4;
                            }
                            else{
                                estado = 0;
                                break;
                            }
                        }
                        else{
                            if(estado == 4){
                                if((cadeia[i]>=48) && (cadeia[i]<=57)){
                                    estado = 4;
                                }
                                else{
                                    estado = 0;
                                    break;
                                }
                            }//end estado ==4
                        }//end else estado ==4
                    }//end else estado ==3
                }//end else estado ==2
            }//end else estado ==1
        }//end if
        else{
            estado = 0;
            break;
        }
    }//end for
    if(estado == 2)
        printf("\n Numero inteiro reconhecido \n");
    else{
        if(estado == 4)
            printf("\n Numero real reconhecido \n");
        else
            printf("\n Numero nao reconhecido \n");
    }//end else
}//end void reconhece

int main(int argc, char **argv){
    char cadeia[TAMANHO];

    while(1){
        printf("\n Entrada = ");
        scanf("%s", cadeia);

        if(strcmp(cadeia,"s")==0)
            break;

        reconhece(cadeia);
        getchar();
    }//end while
    printf("\n Terminando ... \n");
    return 0;
}//end main

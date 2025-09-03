#include <stdio.h>

typedef struct ts_transicao
{
    int estado_atual;
    char simbolo;
    int proximo_estado;
} transicao;

typedef struct ts_
{
    char *alfabeto;
    int *estados;
    int estado_inicial;
    int *estados_finais;
    transicao *transicoes;
} automato;

void inicializa_automato(automato *aut, int *est, char *alf, transicao *trans, int est_ini, int *est_fin)
{
    aut->alfabeto=alf;
    aut->estados=est;
    aut->estado_inicial=est_ini;
    aut->estados_finais=est_fin;
    aut->transicoes=trans;
}

void verificaPalavra(automato* automato, char* palavra){
   int posPalavra = 0, posAlfabeto = 0, posTransicao = 0, i = 0;
   int estadoAtual = automato->estado_inicial;
   while(palavra[posPalavra] != '\0'){ // Enquanto não chegar no fim da palavra
      while(automato->alfabeto[posAlfabeto] != palavra[posPalavra]) {
         if(automato->alfabeto[posAlfabeto] == '\0'){
            printf("Palavra invalida\n");
            return;
         }
         else posAlfabeto++;
      }
      while(automato->transicoes[posTransicao].estado_atual != estadoAtual || 
            automato->transicoes[posTransicao].simbolo != palavra[posPalavra]){ // Enquanto não encontrar uma transição válida
         if(automato->transicoes[posTransicao].estado_atual == -1){
            printf("Palavra invalida\n");
            return;
         }
         else posTransicao++;
      }
      printf("Estado atual: %d\n", estadoAtual);
      printf("Simbolo: %c\n", palavra[posPalavra]);
      printf("Proximo estado: %d\n\n", automato->transicoes[posTransicao].proximo_estado);
      estadoAtual = automato->transicoes[posTransicao].proximo_estado;
      posPalavra++;
      posAlfabeto = posTransicao = 0;
   }
   while(automato->estados_finais[i] != -1){
         if(estadoAtual == automato->estados_finais[i]){
            printf("Palavra valida\n");
            return;
         }
         i++;
      }
   printf("Palavra invalida\n");
   return;
}

int main(void){
   char *palavra;
   
   int estados[] = {1, 2, 3, 4, 5, 6, 7, -1};
   char alfabeto[] = {'I', 'V', 'X'};
   int estadoInicial = 1;
   int estadosFinais[] = {2, 3, 4, 5, 6, 7, -1};
   transicao transicoes[] = {
      {1, 'I', 2},
      {1, 'X', 4},
      {1, 'V', 6},
      {2, 'I', 3},
      {2, 'V', 4},
      {2, 'X', 5},
      {3, 'I', 5},
      {6, 'I', 7},
      {7, 'I', 3},
      {-1,'\0', -1}
   };
   automato automato;

   inicializa_automato(&automato, estados, alfabeto, transicoes, estadoInicial, estadosFinais);
   printf("Digite uma palavra: ");
   scanf("%s", palavra);
   verificaPalavra(&automato, palavra);

   return 0;
}
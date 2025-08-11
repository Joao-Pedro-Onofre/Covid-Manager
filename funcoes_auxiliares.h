#ifndef FUNCOES_AUXILIARES_H_INCLUDED
#define FUNCOES_AUXILIARES_H_INCLUDED

#define MAX_STRING 50

typedef struct {
    int dia, mes, ano;
} tipoData;

int lerInteiro(char mensagem[MAX_STRING], int minimo, int maximo);
void lerString(char mensagem[MAX_STRING], char vetorCaracteres[MAX_STRING], int maximoCaracteres);
tipoData lerData(void);
//float lerFloat(char mensagem[MAX_STRING], float minimo, float maximo);
void limpaBufferStdin(void);
char menu(int num_membros, int numTestes, int testesRealizados, int membros_vacinados);

#endif // FUNCOES_AUXILIARES_H_INCLUDED

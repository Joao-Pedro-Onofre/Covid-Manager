#ifndef FUNCOES_MEMBROS_H_INCLUDED
#define FUNCOES_MEMBROS_H_INCLUDED

#define MAX_STRING 50
#define MAX_ELEMENTOS 200
#define TEMPO_QUARENTENA 15
#define TEMPO_PROFILATICO 15

#include "funcoes_auxiliares.h"


typedef struct {
    int num_utente;
    char nome[MAX_STRING];
    int membro;
    int ano_nasc;
    int estado_confi;
    int estado_vacina;
    tipoData data_vacina;
    int testesUtente;
} tipoMembro;

typedef struct{
    int num_utente;
    int tipo_confinamento;
    tipoData data_confinamento;
    int tempo_confinamento;
} tipoConfinamento;

char menuAlterarMembro(int numUtente);
int procurarMembro(int numAProcurar, tipoMembro v[], int quant);
int registarMembro(int num_membros, tipoMembro vector_membros[], int *membros_vacinados,int *confinamentosRealizados);
void alterarMembro(int num_membros, tipoMembro vector_membros[], int *membros_vacinados, int *confinamentosRealizados);

void gravaFicheiroBinarioMembro(tipoMembro vector_membros[], int num_membros, int membros_vacinados, int confinamentosRealizados);
void leFicheiroBinarioMembro(tipoMembro vector_membros[], int *num_membros, int *membros_vacinados, int *confinamentosRealizados);
tipoConfinamento *listarConfinamentos(tipoMembro vector_membros[], int num_membros, tipoConfinamento vector_confinamento[], int *confinamentosRealizados);
void registarConfinamentoMembro(tipoMembro vector_membros[], int posicao_membro, int *confinamentosRealizados);

#endif // FUNCOES_MEMBROS_H_INCLUDED

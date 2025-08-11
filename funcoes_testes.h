#ifndef FUNCOES_TESTES_H_INCLUDED
#define FUNCOES_TESTES_H_INCLUDED

#define MAX_ELEMENTOS 200
#define MAX_TESTES 50

#include "funcoes_membros.h"

typedef struct {
    char designa[MAX_STRING];
    int id_teste;
    int tipo_teste;
    tipoData data_teste;
    int num_utente;
    int resultado;
    int hora;
    int minutos;
} tipoDiagnostico;

void mostrarAgendamento(tipoMembro e[MAX_ELEMENTOS], tipoDiagnostico v[MAX_TESTES], int limiteTestes, int limiteUtentes);
tipoDiagnostico *Agendamento(tipoDiagnostico v[], int *quant, tipoMembro u[], int num_membros);
void alterarAgendamento(tipoDiagnostico v[], tipoMembro u[], int posUte, int quant, int num_membros);
tipoDiagnostico *introResultado(tipoDiagnostico v[], tipoMembro u[], int *numTestesRealizados, int *quant, int num_membros, int *confinamentosRealizados);
int procurarTeste(char nomeAProcurar[MAX_STRING], tipoMembro e[], tipoDiagnostico v[], int limiteTestes, int limiteUtentes, int *pos_utente);
int procurarData(tipoDiagnostico v[], int quant, int diaAProcurar, int mesAProcurar, int anoAProcurar);
void mostrarTeste(tipoMembro e[], tipoDiagnostico v[], int posUten, int posTest, int limiteTestes, int num_membros);

void gravaFicheiroBinarioTestes(tipoDiagnostico vector_testes[], int num_testes, int testesRealizados);
tipoDiagnostico *leFicheiroBinarioTestes(tipoDiagnostico vector_testes[], int *num_testes, int *testesRealizados);
void gravaFicheiroTexto(tipoDiagnostico v[], tipoMembro u[], int quantTestes, int quantMembros);
void listarMembros(tipoMembro vector_membros[], int num_membros, int num_testes, tipoDiagnostico vector_testes[]);

int testeRecente(tipoDiagnostico v[], int quant);
void listarRecente(tipoDiagnostico v[], int quantTestes, int pos, tipoMembro u[], int quantUtentes);
void dadosEstatisticos(tipoDiagnostico vector_testes[], tipoMembro vector_membros[], int num_membros, int num_testes, int testesRealizados);
int gravaFicheiroTextoConfinamentos(tipoConfinamento confinamento, tipoMembro u[], int posUte, tipoDiagnostico v[], int pos, int confinamentosRealizados);



#endif // FUNCOES_TESTES_H_INCLUDED

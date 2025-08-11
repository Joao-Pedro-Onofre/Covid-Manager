#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <locale.h>
#include <string.h>
#include <malloc.h>

#include "funcoes_auxiliares.h"
#include "funcoes_membros.h"
#include "funcoes_testes.h"

#define MAX_STRING 50
#define MAX_ELEMENTOS 200
#define MAX_TESTES 50
#define TEMPO_QUARENTENA 15
#define TEMPO_PROFILATICO 15

//_______________________ DECLARAÇÃO DE FUNÇÕES ______________________


int main() {
    int num_membros = 0, aux_num_utente, posicao_membro, membros_vacinados = 0;
    int numTestes = 0, posicao_teste, posicao_utente, testesRealizados = 0, aux_num_agendamento, confinamentosRealizados = 0;
    char aux_designa_agendamento[MAX_STRING];

    tipoMembro vector_membros[MAX_ELEMENTOS];
    //tipoDiagnostico vector_teste[MAX_TESTES];

    tipoConfinamento *vector_confinamento;
    vector_confinamento = NULL;

    tipoDiagnostico *vector_teste;
    vector_teste = NULL;

    setlocale(LC_ALL, "");
    char opcao;

    leFicheiroBinarioMembro(vector_membros, &num_membros, &membros_vacinados, &confinamentosRealizados);
    vector_teste = leFicheiroBinarioTestes(vector_teste, &numTestes, &testesRealizados);

    do {
        opcao = menu(num_membros, numTestes, testesRealizados, membros_vacinados);
        switch(opcao) {
        case 'A':
            num_membros = registarMembro(num_membros, vector_membros, &membros_vacinados, &confinamentosRealizados);
            break;
        case 'B':
            listarMembros(vector_membros, num_membros, numTestes, vector_teste);
            break;
        case 'C':
            alterarMembro(num_membros, vector_membros, &membros_vacinados, &confinamentosRealizados);
            break;
        case 'D':
            vector_confinamento = listarConfinamentos(vector_membros, num_membros, vector_confinamento, &confinamentosRealizados);
            break;
        case 'E':
            vector_teste = Agendamento( vector_teste, &numTestes, vector_membros, num_membros);
            break;
        case 'F':
            mostrarAgendamento(vector_membros, vector_teste, numTestes, num_membros);
            break;
        case 'G':
            alterarAgendamento(vector_teste, vector_membros, posicao_utente, numTestes, num_membros);
            break;
        case 'H':
            mostrarTeste(vector_membros, vector_teste, posicao_utente, posicao_teste, numTestes, num_membros);
            break;
        case 'I':
            vector_teste = introResultado(vector_teste, vector_membros, &testesRealizados, &numTestes, num_membros, &confinamentosRealizados);
            break;
        case 'J':
            dadosEstatisticos(vector_teste, vector_membros, num_membros, numTestes, testesRealizados);
            break;
        }
    } while(opcao != 'S');
    gravaFicheiroBinarioMembro(vector_membros, num_membros, membros_vacinados, confinamentosRealizados);
    gravaFicheiroBinarioTestes(vector_teste, numTestes, testesRealizados);
    free(vector_teste);
    return 0;
}



#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "funcoes_membros.h"


char menuAlterarMembro(int numUtente) {
    int op;
    printf("\n************************ Alterar membro %d ************************\n", numUtente);
    printf("1 - Numero de utente\n");
    printf("2 - Nome do membro\n");
    printf("3 - Tipo de membro\n");
    printf("4 - Ano de nascimento\n");
    printf("5 - Estado de confinamento\n");
    printf("6 - Estado de vacinação\n");
    printf("7 - Sair\n");
    printf("Opcao--> ");
    scanf("%d", &op);
    limpaBufferStdin();
    op = toupper(op);
    return op;
}

int procurarMembro(int numAProcurar, tipoMembro v[], int quant) {
    int pos = -1, i;
    for (i = 0; i < quant; i++) {
        if(v[i].num_utente == numAProcurar) {
            pos = i;
            i = quant;
        }
    }
    return pos;
}

int registarMembro(int num_membros, tipoMembro vector_membros[], int *membros_vacinados, int *confinamentosRealizados) {
    int aux_num_utente, posicao_membro;
    if(num_membros < MAX_ELEMENTOS) {

        aux_num_utente = num_membros + 1; //lerInteiro("Indique o numero do membro: ", 1, 200);
        posicao_membro = procurarMembro(aux_num_utente, vector_membros, num_membros);

        if(posicao_membro == -1) {
            vector_membros[num_membros].num_utente = aux_num_utente;
            lerString("Indique nome: ", vector_membros[num_membros].nome, MAX_STRING);
            vector_membros[num_membros].membro = lerInteiro("Indique o tipo de membro (1 - Estudante),(2 - Docente),(3 - Tecnico):\n", 1, 3);
            vector_membros[num_membros].ano_nasc = lerInteiro("Indique o ano de nascimento:", 1920, 2021);
            vector_membros[num_membros].estado_confi = lerInteiro("Indique o estado de confinamento (1 - Nao Confinado),(2 - Quarentena),(3 - Isolamento Profilatico):\n", 1, 3);
            vector_membros[num_membros].estado_vacina = lerInteiro("Indique o estado de vacinacao (1 - Sem Vacina),(2 - Dose 1),(3 - Dose 2),(4 - Dose 3):\n", 1, 4);

            if(vector_membros[num_membros].estado_confi == 2 || vector_membros[num_membros].estado_confi == 3) {
                registarConfinamentoMembro(vector_membros, num_membros, &(*confinamentosRealizados));
            }

            if(vector_membros[num_membros].estado_vacina == 1) {

                vector_membros[num_membros].data_vacina.dia = -1;
                vector_membros[num_membros].data_vacina.mes = -1;
                vector_membros[num_membros].data_vacina.ano = -1;
            } else {
                vector_membros[num_membros].data_vacina = lerData();
            }

            if(vector_membros[num_membros].estado_vacina == 2 || vector_membros[num_membros].estado_vacina == 3 || vector_membros[num_membros].estado_vacina == 4) {
                (*membros_vacinados) ++;
            }
            vector_membros[num_membros].testesUtente = 0;
            num_membros++;
            printf("O membro foi inserido com sucesso");
        } else {
            printf("Já foi registado um membro com o numero escolhido\n");
        }

    }

    return num_membros;
}

void alterarMembro(int num_membros, tipoMembro vector_membros[], int *membros_vacinados, int *confinamentosRealizados) {
    int posicao_membro_nova, aux_novo_num_utente = 0, aux_num_utente, posicao_membro;
    char opcao;

    aux_num_utente = lerInteiro("Indique o numero de utente do membro que prentende alterar:", 1, 200);
    posicao_membro = procurarMembro(aux_num_utente, vector_membros, num_membros);

    if(posicao_membro != -1) {
        do {
            opcao = menuAlterarMembro(aux_num_utente);
            switch(opcao) {
            case 1:
                do {
                    aux_novo_num_utente = lerInteiro("Indique o novo numero de utente do membro: ", 1, 200);
                    posicao_membro_nova = procurarMembro(aux_novo_num_utente, vector_membros, num_membros);
                    if(posicao_membro_nova == -1) {
                        printf("Não existe nenhum membro com esse numero de utente!\n");
                        vector_membros[posicao_membro].num_utente = aux_novo_num_utente;
                        printf("\nO numero do membro foi alterado com sucesso!\n");
                    }
                } while(posicao_membro_nova != -1);

                break;
            case 2:
                lerString("Alterar o nome para: ", vector_membros[posicao_membro].nome, MAX_STRING);
                printf("\nO nome do membro foi alterado com sucesso!\n");
                break;
            case 3:
                vector_membros[posicao_membro].membro = lerInteiro("Alterar o tipo de membro para (1 - Estudante),(2 - Docente),(3 - Tecnico):\n", 1, 3);
                printf("\nO tipo de membro membro foi alterado com sucesso!\n");
                break;
            case 4:
                vector_membros[posicao_membro].ano_nasc = lerInteiro("Alterar o ano de nascimento para:", 1920, 2100);
                printf("\nO ano de nascimento do membro foi alterado com sucesso!\n");
                break;
            case 5:
                vector_membros[posicao_membro].estado_confi = lerInteiro("Alterar o estado de confinamento para (1 - Nao Confinado),(2 - Quarentena),(3 - Isolamento Profilatico):\n", 1, 3);
                registarConfinamentoMembro(vector_membros, posicao_membro, &(*confinamentosRealizados));
                printf("\nO estado de confinamento do membro foi alterado com sucesso!\n");
                break;
            case 6:
                vector_membros[posicao_membro].estado_vacina = lerInteiro("Alterar o estado de vacinação para (1 - Sem Vacina),(2 - Dose 1),(3 - Dose 2),(4 - Dose 3):\n", 1, 4);
                vector_membros[posicao_membro].data_vacina = lerData();
                if(vector_membros[posicao_membro].estado_vacina == 2 || vector_membros[posicao_membro].estado_vacina == 3 || vector_membros[posicao_membro].estado_vacina == 4) {
                    (*membros_vacinados)++;
                }
                printf("\nO estado de vacinação do membro foi alterado com sucesso!\n");
                break;
            }
        } while(opcao != 7);
    } else {
        printf("O membro que escolheu não existe");
    }
}

void registarConfinamentoMembro(tipoMembro vector_membros[], int posicao_membro, int *confinamentosRealizados) {
    FILE *fich;
    tipoConfinamento confinamento;
    if(vector_membros[posicao_membro].estado_confi == 3 || vector_membros[posicao_membro].estado_confi == 2) {
        confinamento.num_utente = vector_membros[posicao_membro].num_utente;
        confinamento.tipo_confinamento = vector_membros[posicao_membro].estado_confi;
        confinamento.data_confinamento = lerData();
        //confinamento.data_confinamento.dia = v[pos].data_teste.dia;
        //confinamento.data_confinamento.mes = v[pos].data_teste.mes;
        //confinamento.data_confinamento.ano = v[pos].data_teste.ano;
        if(vector_membros[posicao_membro].estado_confi == 3) {
            confinamento.tempo_confinamento = TEMPO_PROFILATICO;
        } else {
            confinamento.tempo_confinamento = TEMPO_QUARENTENA;
        }

        fich = fopen("listaConfinamentos.txt", "a");

        if(fich != NULL) {

            fprintf(fich,"%d\n",confinamento.num_utente);
            fprintf(fich,"%d\n",confinamento.tipo_confinamento);
            fprintf(fich,"%d\n",confinamento.data_confinamento.dia);
            fprintf(fich,"%d\n",confinamento.data_confinamento.mes);
            fprintf(fich,"%d\n",confinamento.data_confinamento.ano);
            fprintf(fich,"%d\n", confinamento.tempo_confinamento);

            fclose(fich);
            (*confinamentosRealizados)++;
        } else {
            printf("\n*** ERRO A ABRIR FICHEIRO ***\n");
        }
    }
}


void gravaFicheiroBinarioMembro(tipoMembro vector_membros[], int num_membros, int membros_vacinados, int confinamentosRealizados) {
    FILE *ficheiro_membros;

    ficheiro_membros = fopen("membros.dat", "wb");
    if(ficheiro_membros != NULL) {
        fwrite(&confinamentosRealizados, sizeof(int), 1, ficheiro_membros);
        fwrite(&num_membros, sizeof(int), 1, ficheiro_membros);
        fwrite(&membros_vacinados, sizeof(int), 1, ficheiro_membros);
        fwrite(vector_membros, sizeof(tipoMembro), num_membros, ficheiro_membros);
        fclose(ficheiro_membros);
    } else {
        printf("ERRO AO ABRIR O FICHEIRO");
    }
}

void leFicheiroBinarioMembro(tipoMembro vector_membros[], int *num_membros, int *membros_vacinados, int *confinamentosRealizados) {
    FILE *ficheiro_membros;

    ficheiro_membros = fopen("membros.dat", "rb");
    if(ficheiro_membros != NULL) {
        fread(&*confinamentosRealizados, sizeof(int), 1, ficheiro_membros);
        fread(&*num_membros, sizeof(int), 1, ficheiro_membros);
        fread(&*membros_vacinados, sizeof(int), 1, ficheiro_membros);
        fread(vector_membros, sizeof(tipoMembro), *num_membros, ficheiro_membros);
        fclose(ficheiro_membros);
    } else {
        printf("Ficheiro membros: Não disponivel");
    }
}

tipoConfinamento *listarConfinamentos(tipoMembro vector_membros[], int num_membros, tipoConfinamento vector_confinamento[], int *confinamentosRealizados) {
    int i, j;
    FILE *ficheiro_confinamentos;
    tipoConfinamento *antigo_aux = vector_confinamento;

    if(*confinamentosRealizados > 0) {
        ficheiro_confinamentos = fopen("listaConfinamentos.txt", "r");
        if(ficheiro_confinamentos != NULL) {
            vector_confinamento = realloc(vector_confinamento, sizeof(tipoConfinamento)*(*confinamentosRealizados));
            if(vector_confinamento == NULL) {
                printf("\nERRO A RESERVAR MEMÓRIA!");
                vector_confinamento = antigo_aux;
            } else {
                for(i = 0; i < *confinamentosRealizados; i++) {
                    fscanf(ficheiro_confinamentos, "%d", &vector_confinamento[i].num_utente);
                    fscanf(ficheiro_confinamentos, "%d", &vector_confinamento[i].tipo_confinamento);
                    fscanf(ficheiro_confinamentos, "%d", &vector_confinamento[i].data_confinamento.dia);
                    fscanf(ficheiro_confinamentos, "%d", &vector_confinamento[i].data_confinamento.mes);
                    fscanf(ficheiro_confinamentos, "%d", &vector_confinamento[i].data_confinamento.ano);
                    fscanf(ficheiro_confinamentos, "%d", &vector_confinamento[i].tempo_confinamento);
                }
            }
            fclose(ficheiro_confinamentos);


            printf("----------- Lista de confinamentos da comunidade -----------\n\n");
            for(i = 0; i < *confinamentosRealizados; i ++) {
                for(j = 0; j < num_membros; j++) {
                    if(vector_confinamento[i].num_utente == vector_membros[j].num_utente) {
                        printf("Nº Membro: %d\n\tNome:%s\n\tTipo de isolamento: %s\n", vector_confinamento[i].num_utente, vector_membros[j].nome, vector_confinamento[i].tipo_confinamento==2?"Quarentena":"Isolamento Prófilatico");
                        printf("Data confinamento: %d-%d-%d\n", vector_confinamento[i].data_confinamento.dia, vector_confinamento[i].data_confinamento.mes, vector_confinamento[i].data_confinamento.ano);
                        printf("Tempo de confinamento: %d dias\n", vector_confinamento[i].tempo_confinamento);
                        printf("\n____________________________________________________________\n");
                    }
                }
            }

        }
    } else {
        printf("\nAinda não foram realizados confinamentos!!\n");
    }
    return vector_confinamento;

}



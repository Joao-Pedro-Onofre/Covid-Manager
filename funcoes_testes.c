#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "funcoes_testes.h"

void listarRecente(tipoDiagnostico v[], int quantTestes, int pos, tipoMembro u[], int quantUtentes) {
    int i, j;
    for (i = 0; i < quantUtentes; i++) {
        for (j = 0; j < quantTestes; j++) {
            if (v[j].resultado == -1) {
                continue;
            }
            if(v[j].data_teste.ano == v[pos].data_teste.ano && v[j].data_teste.mes == v[pos].data_teste.mes && v[j].data_teste.dia == v[pos].data_teste.dia && v[j].num_utente == u[i].num_utente) {
                printf("--------------------------------------------------------------------\n");
                printf("Nome: %s   Número de Utente: %d  Designação do Teste: %s\n", u[i].nome, u[i].num_utente, v[j].designa);
                printf("Tipo de Utente: %s  Tipo de Teste: %s\n", u[i].membro == 1 ? "Estudante" : u[i].membro == 2 ? "Docente" : "Técnico", v[j].tipo_teste == 1 ? "PCR" : "Antigénio");
                printf("Data do teste: %d-%d-%d    Hora do Teste: %d Horas\n", v[j].data_teste.dia, v[j].data_teste.mes, v[j].data_teste.ano, v[j].hora);
                printf("Resultado: %s   Duração: %d minutos\n", v[j].resultado == 1 ? "Positivo" : v[j].resultado == 2 ? "Negativo" : "Inconclusivo", v[j].minutos);
            }
        }
    }
}

int testeRecente(tipoDiagnostico v[], int quant) {
    int i, anoAProcurar, mesAProcurar, diaAProcurar, pos;

    for (i = 0; i < quant; i++) {
        if (v[i].resultado == -1) {
            continue;// passa para o [i] a seguir
        }

        if (v[i].data_teste.ano > anoAProcurar) {
            anoAProcurar = v[i].data_teste.ano;
            mesAProcurar = v[i].data_teste.mes;
            diaAProcurar = v[i].data_teste.dia;
            pos = i;
        } else if(v[i].data_teste.ano == anoAProcurar && v[i].data_teste.mes > mesAProcurar) {
            anoAProcurar = v[i].data_teste.ano;
            mesAProcurar = v[i].data_teste.mes;
            diaAProcurar = v[i].data_teste.dia;
            pos = i;
        } else if (v[i].data_teste.ano == anoAProcurar && v[i].data_teste.mes == mesAProcurar && v[i].data_teste.dia > diaAProcurar) {
            anoAProcurar = v[i].data_teste.ano;
            mesAProcurar = v[i].data_teste.mes;
            diaAProcurar = v[i].data_teste.dia;
            pos = i;
        }
    }
    return pos;
}

void mostrarTeste(tipoMembro u[], tipoDiagnostico v[], int posUten, int posTest, int limiteTestes, int num_membros) {
    int i, numPos = 0;
    char aux_designa_agendamento[MAX_STRING];

    if(limiteTestes != 0) {
        lerString("Indique a designação do teste: ", aux_designa_agendamento, MAX_STRING);
        posTest = procurarTeste(aux_designa_agendamento, u, v, limiteTestes, num_membros, &posUten);
        if(v[posTest].resultado != -1) {

            for(i = 0; i < limiteTestes; i++) {
                if(u[posUten].num_utente == v[i].num_utente && v[i].resultado == 1) {
                    numPos++;
                }
            }
            printf("--------------------------------------------------------------------\n");
            printf("Nome: %s    Número de Utente: %d   Número do Teste: %d\n", u[posUten].nome, u[posUten].num_utente, v[posTest].id_teste);
            printf("Tipo de Utente: %s  Tipo de Teste: %s\n", u[posUten].membro==1?"Estudante":u[posUten].membro==2?"Docente":"Técnico", v[posTest].tipo_teste==1?"PCR":"Antigénio");
            printf("Data do teste: %d-%d-%d    Hora do Teste: %d Horas\n", v[posTest].data_teste.dia, v[posTest].data_teste.mes, v[posTest].data_teste.ano, v[posTest].hora);
            printf("Resultado: %s   Duração: %d minutos\n", v[posTest].resultado==1?"Positivo":v[posTest].resultado==2?"Negativo":"Inconclusivo", v[posTest].minutos);
            printf("Quantidade de Testes Positivos: %d\n", numPos);

        } else {
            printf("\nO nome do teste é invalido ou o teste ainda não foi realizado\n");
        }
    } else {
        printf("\nNão há testes!\n\n");
    }
}

void mostrarAgendamento(tipoMembro u[], tipoDiagnostico v[], int limiteTestes, int limiteUtentes) {
    int i, j;
    if(limiteTestes != 0) {
        for(i = 0; i < limiteTestes; i++) {
            for(j = 0; j < limiteUtentes; j++) {
                if(u[j].num_utente == v[i].num_utente) {
                    printf("--------------------------------------------------------------------\n");
                    printf("Nome: %s   Número de Utente: %d  Designação do Teste: %s\n", u[j].nome, u[j].num_utente, v[i].designa);
                    printf("Tipo de Teste: %s   Hora do Teste: %d Horas\n", v[i].tipo_teste==1?"PCR":"Antigénio", v[i].hora);
                    printf("Data do teste: %d-%d-%d Número do Teste: %d\n", v[i].data_teste.dia, v[i].data_teste.mes, v[i].data_teste.ano, v[i].id_teste);
                    if(v[i].resultado != -1) {
                        printf("Resultado: %s  Duração: %d minutos\n", v[i].resultado==1?"Positivo":v[i].resultado==2?"Negativo":"Inconclusivo", v[i].minutos);
                    }
                }
            }
        }
    }else{
        printf("\nNão existem agendamentos!\n\n");
    }
}

tipoDiagnostico *Agendamento(tipoDiagnostico v[], int *quant, tipoMembro u[], int num_membros) {
    int numTestesPCR = 0, aux_tipo_teste, aux_id_teste, posicao_teste, posicao_utente, aux_num_utente, posicao_membro;
    tipoDiagnostico *antigo_aux = v;
    if(num_membros != 0) {
        aux_num_utente = lerInteiro("Indique o número do membro", 1, 200);
        posicao_membro = procurarMembro(aux_num_utente, u, num_membros);
        if(posicao_membro != -1 && *quant < MAX_TESTES) {

            aux_tipo_teste = lerInteiro("Indique o tipo de teste a efetuar (1 - PCR),(2 - Antigénio)\n", 1, 2);
            v = realloc(v, sizeof(tipoDiagnostico)*(*quant+1));

            if(v == NULL) {
                printf("\nERRO A RESERVAR MEMÓRIA!");
                v = antigo_aux;
            } else {
                if (aux_tipo_teste == 1) {
                    do {
                        v[*quant].data_teste = lerData();
                        numTestesPCR = procurarData(v, *quant, v[*quant].data_teste.dia, v[*quant].data_teste.mes, v[*quant].data_teste.ano);
                        if(numTestesPCR > 15) {
                            printf("\nNão se podem marcar mais testes desse tipo para essa data!!\n\n");
                        }
                    } while (numTestesPCR > 15);
                    v[*quant].tipo_teste = aux_tipo_teste;
                } else {
                    v[*quant].data_teste = lerData();
                    v[*quant].tipo_teste = aux_tipo_teste;
                }

                do {
                    lerString("\nIndique a designação do teste: ", v[*quant].designa, MAX_STRING);
                    posicao_teste = procurarTeste(v[*quant].designa, u, v, *quant, num_membros, &posicao_utente);
                    if (posicao_teste != -1) {
                        printf("\nJá existe um teste com essa designação!!");
                    }
                } while (posicao_teste != -1);

                v[*quant].num_utente = aux_num_utente;
                v[*quant].hora = lerInteiro("Indique a hora da colheita", 0, 23);
                v[*quant].resultado = -1;
                v[*quant].minutos = -1;
                v[*quant].id_teste = *quant;
                v[*quant].id_teste++;
                (*quant)++;
            }
            printf("\nTeste agendado com sucesso!\n");
            return v;

        }else {
            printf("\nNão é possível fazer agendamentos!\n");
        }

    }else {
        printf("\nNão há utentes... \n\n");
    }

}

void alterarAgendamento(tipoDiagnostico v[], tipoMembro u[], int posUte, int quant, int num_membros) {
    int numTestesPCR = 0, pos;
    char aux_designa_agendamento[MAX_STRING];

    if(quant != 0) {
        lerString("Indique a designação do teste: ", aux_designa_agendamento, MAX_STRING);
        pos = procurarTeste(aux_designa_agendamento, u, v, quant, num_membros, &posUte);
        if(v[pos].resultado == -1) {

            printf("\nUtente: %s Número de Utente: %d Hora do Teste: %d\n", u[pos].nome, v[pos].id_teste, v[pos].hora);
            printf("Data do teste: %d-%d-%d\n", v[pos].data_teste.dia, v[pos].data_teste.mes, v[pos].data_teste.ano);
            do {
                v[pos].data_teste = lerData();
                numTestesPCR = procurarData(v, quant, v[pos].data_teste.dia,v[pos].data_teste.mes, v[pos].data_teste.ano);
                if(numTestesPCR >= 15) {
                    printf("\nNão se podem marcar mais testes desse tipo para essa data!\n\n");
                }
            } while (numTestesPCR >= 15);
            printf("\nHora do teste alterada com sucesso!\n");

        } else {
            printf("\nDesignação de teste inválida!\n");
        }
    }else {
        printf("\nNão existem agendamentos para alterar!\n\n");
    }
}

tipoDiagnostico *introResultado(tipoDiagnostico v[], tipoMembro u[], int *numTestesRealizados, int *quant, int num_membros, int *confinamentosRealizados) {
    FILE *fich;
    int aux_resultado, posicao_teste, posicao_utente, pos, posUte, numTestesPCR;
    tipoDiagnostico *antigo_aux = v;
    tipoConfinamento confinamento;
    char aux_designa_agendamento[MAX_STRING];

    if(*quant != 0) {

        lerString("Indique a designação do teste: ", aux_designa_agendamento, MAX_STRING);
        pos = procurarTeste(aux_designa_agendamento, u, v, *quant, num_membros, &posUte);

        if(v[pos].resultado == -1) {
            printf("Utente: %s Número de Utente: %d Hora do Teste: %d\n", u[posUte].nome, v[posUte].num_utente, v[pos].hora);
            printf("Data do teste: %d-%d-%d Tipo de Teste: %s\n", v[pos].data_teste.dia, v[pos].data_teste.mes, v[pos].data_teste.ano, v[pos].tipo_teste==1?"PCR":"Antigénio");
            aux_resultado = lerInteiro("Indique o resultado (1 - Positivo), (2 - Negativo), (3 - Inconclusivo)", 1, 3);
            switch(aux_resultado) {
            case 1:
                v[pos].minutos = lerInteiro("Quantos minutos demorou a colheita?", 0, 59);
                v[pos].resultado = aux_resultado;
                u[posUte].estado_confi = 3;

                if(v[pos].tipo_teste == 2) {
                    printf("\nComo o resultado é positivo, será marcado um teste PCR e o membro será colocado em isolamento prófilático\n");
                    v = realloc(v, sizeof(tipoDiagnostico)*(*quant+1));

                    if(v == NULL) {
                        printf("\nERRO A RESERVAR MEMÓRIA!");
                        v = antigo_aux;
                    } else {
                        u[posUte].estado_confi = 2;

                        v[*quant].tipo_teste = 1;
                        do {
                            v[*quant].data_teste = lerData();
                            numTestesPCR = procurarData(v, *quant, v[*quant].data_teste.dia, v[*quant].data_teste.mes, v[*quant].data_teste.ano);
                            if(numTestesPCR > 15) {
                                printf("\nNão se podem marcar mais testes desse tipo para essa data!!\n\n");
                            }
                        } while (numTestesPCR > 15);

                        v[*quant].num_utente = u[posUte].num_utente;

                        do {
                            lerString("\nIndique a designação do novo teste: ", v[*quant].designa, MAX_STRING);
                            posicao_teste = procurarTeste(v[*quant].designa, u, v, *quant, num_membros, &posicao_utente);
                            if (posicao_teste != -1) {
                                printf("\nJá existe um teste com essa designação!!");
                            }
                        } while (posicao_teste != -1);

                        v[*quant].hora = lerInteiro("Indique a hora da colheita", 0, 23);
                        v[*quant].resultado = -1;
                        v[*quant].minutos = -1;
                        v[*quant].id_teste = *quant;
                        v[*quant].id_teste++;
                        (*quant)++;
                    }
                } else {
                    printf("\nComo o resultado é positivo, o membro será colocado em isolamento prófilático\n");
                }

                *confinamentosRealizados = gravaFicheiroTextoConfinamentos(confinamento, u, posUte, v, pos, *confinamentosRealizados);

                break;
            case 2:
                v[pos].minutos = lerInteiro("Quantos minutos demorou a colheita?", 0, 59);
                v[pos].resultado = aux_resultado;
                break;
            case 3:
                v[pos].minutos = lerInteiro("Quantos minutos demorou a colheita?", 0, 59);
                printf("\nComo o resultado é inconclusivo, será marcado um teste PCR e o membro será colocado em quarentena\n");
                v[pos].resultado = aux_resultado;

                v = realloc(v, sizeof(tipoDiagnostico)*(*quant+1));

                if(v == NULL) {
                    printf("\nERRO A RESERVAR MEMÓRIA!");
                    v = antigo_aux;
                } else {
                    u[posUte].estado_confi = 2;

                    v[*quant].tipo_teste = 1;
                    do {
                        v[*quant].data_teste = lerData();
                        numTestesPCR = procurarData(v, *quant, v[*quant].data_teste.dia, v[*quant].data_teste.mes, v[*quant].data_teste.ano);
                        if(numTestesPCR > 15) {
                            printf("\nNão se podem marcar mais testes desse tipo para essa data!!\n\n");
                        }
                    } while (numTestesPCR > 15);
                    v[*quant].num_utente = u[posUte].num_utente;

                    do {
                        lerString("\nIndique a designação do novo teste: ", v[*quant].designa, MAX_STRING);
                        posicao_teste = procurarTeste(v[*quant].designa, u, v, *quant, num_membros, &posicao_utente);
                        if (posicao_teste != -1) {
                            printf("\nJá existe um teste com essa designação!!");
                        }
                    } while (posicao_teste != -1);

                    v[*quant].hora = lerInteiro("Indique a hora da colheita do novo teste", 0, 23);
                    v[*quant].resultado = -1;
                    v[*quant].minutos = -1;
                    v[*quant].id_teste = *quant;
                    v[*quant].id_teste++;
                    (*quant)++;
                }
                *confinamentosRealizados = gravaFicheiroTextoConfinamentos(confinamento, u, posUte, v, pos, *confinamentosRealizados);
                break;
            }

            (*numTestesRealizados)++;
            u[posUte].testesUtente++;
            printf("\nResultado de teste inserido com sucesso!\n");
            return v;

            gravaFicheiroTexto(v, u, *numTestesRealizados, num_membros);
        } else {
            printf("\nTeste inserido é inválido, já tem resultado definido ou teste não existe\n");
        }
    } else {
        printf("\nNão há testes para poder introduzir resultados!\n\n");
    }
}


int procurarTeste(char nomeAProcurar[MAX_STRING], tipoMembro e[], tipoDiagnostico v[], int limiteTestes, int limiteUtentes, int *pos_utente) {
    int pos_teste = -1, i, j;
    for(i = 0; i < limiteTestes; i++) {
        for(j = 0; j < limiteUtentes; j++) {
            if(e[j].num_utente == v[i].num_utente && strcmp(nomeAProcurar, v[i].designa) == 0) {
                pos_teste = i;
                *pos_utente = j;
                i = limiteTestes;
                j = limiteUtentes;
            }
        }
    }
    return pos_teste;
}

int procurarData(tipoDiagnostico v[], int quant, int diaAProcurar, int mesAProcurar, int anoAProcurar) {
    int i, numTesteRepetido = 0;
    for (i = 0; i <= quant; i++) {
        if(v[i].data_teste.dia == diaAProcurar && v[i].data_teste.mes == mesAProcurar && v[i].data_teste.ano == anoAProcurar) {
            numTesteRepetido++;
        }
    }
    return numTesteRepetido;
}

void gravaFicheiroBinarioTestes(tipoDiagnostico vector_testes[], int num_testes, int testesRealizados) {
    FILE *ficheiro_testes;

    ficheiro_testes = fopen("testes.dat", "wb");
    if(ficheiro_testes != NULL) {
        fwrite(&num_testes, sizeof(int), 1, ficheiro_testes);
        fwrite(&testesRealizados, sizeof(int), 1, ficheiro_testes);
        fwrite(vector_testes, sizeof(tipoDiagnostico), num_testes, ficheiro_testes);
        fclose(ficheiro_testes);
    } else {
        printf("ERRO AO ABRIR O FICHEIRO");
    }
}

tipoDiagnostico *leFicheiroBinarioTestes(tipoDiagnostico vector_testes[], int *num_testes, int *testesRealizados) {
    FILE *ficheiro_testes;
    tipoDiagnostico *antigo_aux = vector_testes;

    ficheiro_testes = fopen("testes.dat", "rb");
    if(ficheiro_testes != NULL) {
        fread(&*num_testes, sizeof(int), 1, ficheiro_testes);
        fread(&*testesRealizados, sizeof(int), 1, ficheiro_testes);

        vector_testes = realloc(vector_testes, sizeof(tipoDiagnostico)*(*num_testes));
        if(vector_testes == NULL) {
            printf("\nErro ao alocar memória");
            vector_testes = antigo_aux;
        } else {
            fread(vector_testes, sizeof(tipoDiagnostico), *num_testes, ficheiro_testes);
        }
        fclose(ficheiro_testes);
    } else {
        printf("\nFicheiro teste: Não disponivel");
    }
    return vector_testes;
}

void gravaFicheiroTexto(tipoDiagnostico v[], tipoMembro u[], int quantTestes, int quantMembros) {
    FILE *fich;
    int i, j, posTeste;
    fich = fopen("testesEfetuados.txt", "a");

    if(fich != NULL) {
        posTeste = quantTestes - 1;
        fprintf(fich,"--------------------------------------------------------------------\n");
        fprintf(fich,"Designação de teste: %s   Número do Teste: %d   Tipo de Teste: %s\n",v[posTeste].designa , v[posTeste].id_teste, v[posTeste].tipo_teste==1?"PCR":"Antigénio");
        fprintf(fich,"\nData do teste: %d-%d-%d    Hora do Teste: %d Horas\n", v[posTeste].data_teste.dia, v[posTeste].data_teste.mes, v[posTeste].data_teste.ano, v[posTeste].hora);
        fprintf(fich,"\nResultado: %s   Duração: %d minutos\n", v[posTeste].resultado==1?"Positivo":v[posTeste].resultado==2?"Negativo":"Inconclusivo", v[posTeste].minutos);

        fclose(fich);
    } else {
        printf("\n*** ERRO A ABRIR FICHEIRO ***\n");
    }
}

void listarMembros(tipoMembro vector_membros[], int num_membros, int num_testes, tipoDiagnostico vector_testes[]) {
    int i, j, contTestes = 0;

    printf("---------- Lista de membros ----------\n");
    for(i = 0; i < num_membros; i++) {
        contTestes = 0;
        printf("Nº Utente: %d\nNome: %s\nTipo de membro: %s\nAno de nascimento: %d\n", vector_membros[i].num_utente, vector_membros[i].nome, vector_membros[i].membro==1?"Estudante":vector_membros[i].membro==2?"Docente":"Técnico", vector_membros[i].ano_nasc);
        printf("Estado confinamento: %s\nEstado de vacinacao: %s\t", vector_membros[i].estado_confi==1?"Nao Confinado":vector_membros[i].estado_confi==2?"Quarentena":"Isolamento Profilático", vector_membros[i].estado_vacina==1?"Sem vacina":vector_membros[i].estado_vacina==2?"Dose 1":vector_membros[i].estado_vacina==3?"Dose 2":"Dose 3");
        if(vector_membros[i].data_vacina.dia == -1){
            printf(" \n");
        }else{
            printf("Data de vacinação: %d-%d-%d:\n", vector_membros[i].data_vacina.dia, vector_membros[i].data_vacina.mes, vector_membros[i].data_vacina.ano);
        }
        printf("Nº de testes realizados: %d\n", vector_membros[i].testesUtente);
        printf("---------- Testes agendados: ----------\n");
        for(j = 0; j < num_testes; j++) {
            if(vector_membros[i].num_utente == vector_testes[j].num_utente && vector_testes[j].resultado == -1) {
                printf("Numero do teste: %d\n", vector_testes[j].id_teste);
                printf("\tTipo de teste: %s\n", vector_testes[j].tipo_teste==1?"PCR":"Antigénico");
                printf("\tData do teste: %d-%d-%d\n", vector_testes[j].data_teste.dia, vector_testes[j].data_teste.mes, vector_testes[j].data_teste.ano);
            }
        }
        printf("______________________________________\n\n");
    }
}

void dadosEstatisticos(tipoDiagnostico vector_testes[], tipoMembro vector_membros[], int num_membros, int num_testes, int testesRealizados) {
    int i, j, contEstudante = 0, contDocente = 0, contTecnico = 0, somaDuracaoTestes=0, contTipoTeste = 0, menorNumTestes = 0, percentInconc, contTestes, posicao_teste;
    float total = 0.0;
    i = 0;

    printf("---------- Dados Estatisticos ----------\n\n");
    contTestes = 0;
    // CONTADOR DE CADA TIPO DE MEMBRO
    for(i = 0; i < num_membros; i++) {
        vector_membros[i].membro == 1?contEstudante++:vector_membros[i].membro == 2?contDocente++:contTecnico++;

        if(vector_membros[i].testesUtente > 0 ) {
            if(vector_membros[i].num_utente == 1 || vector_membros[i].testesUtente <= menorNumTestes) {
                menorNumTestes = vector_membros[i].testesUtente;
            }
        }
    }
    printf("Nº de Estudantes: %d\nNº de Docentes: %d\nNº de Tecnicos: %d", contEstudante, contDocente, contTecnico);
    printf("\nMembros com menos numero de testes:");

    for(i = 0; i < num_membros; i++) {
        if(vector_membros[i].testesUtente == menorNumTestes) {
            printf("\n\tNº Utente: %d - Nome: %s", vector_membros[i].num_utente, vector_membros[i].nome);
        }
    }


    //CALCULAR TEMPO MEDIO DE CADA TESTE
    if(testesRealizados == 0) {
        printf("\nNão existem testes realizados");
    } else {
        for(i = 0; i < num_testes; i++) {
            if(vector_testes[i].resultado != -1) {
                somaDuracaoTestes = somaDuracaoTestes + vector_testes[i].minutos;
                contTestes ++;
            }
            if(vector_testes[i].resultado == 3) {
                contTipoTeste++;
            }
        }
        total = somaDuracaoTestes / contTestes;
        printf("\nDuração média de cada teste: %2.2f minutos", total);
        percentInconc = ((float)contTipoTeste / num_testes) * 100;
        printf("\nPercentagem de testes inconclusivos: %d%%", percentInconc);

        printf("\nTeste(s) Realizado(s) Mais Recentemente:\n");
        posicao_teste = testeRecente(vector_testes, num_testes);
        listarRecente(vector_testes, num_testes, posicao_teste, vector_membros, num_membros);
    }
    printf("\n\n----------------------------------------");
}

int gravaFicheiroTextoConfinamentos(tipoConfinamento confinamento, tipoMembro u[], int posUte, tipoDiagnostico v[], int pos, int confinamentosRealizados){
    FILE *fich;

    if(u[posUte].estado_confi == 3 || u[posUte].estado_confi == 2){
        confinamento.num_utente = u[posUte].num_utente;
        confinamento.tipo_confinamento = u[posUte].estado_confi;
        confinamento.data_confinamento.dia = v[pos].data_teste.dia;
        confinamento.data_confinamento.mes = v[pos].data_teste.mes;
        confinamento.data_confinamento.ano = v[pos].data_teste.ano;
        if(u[posUte].estado_confi == 3){
            confinamento.tempo_confinamento = TEMPO_PROFILATICO;
        }else{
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
            confinamentosRealizados++;
        } else {
            printf("\n*** ERRO A ABRIR FICHEIRO ***\n");
        }
    }
    return confinamentosRealizados;
}

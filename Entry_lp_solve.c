#include "Entry_lp_solve.h"

void read_components_pills (int nc, int np, Components *components, Pills *pills)
{
    /* Laço para leitura de quantidade diária necessária de cada componente */
    for (int i = 0; i < nc; i++) {
        if (scanf("%d", &components[i].diary_quantity_needed) != 1) {
            fprintf(stderr, "Erro ao ler a quantidade diaria do componente %d\n", i+1);
            exit(EXIT_FAILURE);
        }
    }
    
    /* Laço para leitura da composição e preço de cada comprimido */
    for (int i = 0; i < np; i++) {
        pills[i].composition_for_pills = malloc(nc * sizeof(int));
        if(pills[i].composition_for_pills == NULL) {
            printf("Erro ao alocar memória para a composição do comprimido %d\n", i + 1);
            for (int j = 0; j < i; j++) 
                free(pills[j].composition_for_pills);
            free(components);
            free(pills);
            exit(1);
        }

        for (int j = 0; j < nc; j++) 
            if (scanf("%d", &pills[i].composition_for_pills[j]) != 1) {
                fprintf(stderr, "Erro ao ler a composicao do comprimido %d\n", i+1);
                exit(EXIT_FAILURE);
            }
        
        if (scanf("%d", &pills[i].price) != 1) {
            fprintf(stderr, "Erro ao ler o preco do comprimido %d\n", i+1);
            exit(EXIT_FAILURE);
        }
    }
}

void read_limits (int k, K_limits *k_limits) 
{
    /* Laço para leitura dos limites dos componentes que possuem esta restrição */
    for (int i = 0; i < k; i++) 
        if (scanf("%d %d", &k_limits[i].comp_index, &k_limits[i].limit) != 2) {
            fprintf(stderr, "Erro ao ler os limites restritos\n");
            exit(EXIT_FAILURE);
        }
}

void create_lp_format (FILE *out, int nc, int np, int k, Components *components, Pills *pills, K_limits *k_limits) 
{/* Laço para escrever a função objetivo no arquivo */
    fprintf(out, "min: ");
    for (int i = 0; i < np; i++) {
        fprintf(out, "%dx%d", pills[i].price, i + 1);
        if (i < np - 1) 
            fprintf(out, " + ");
    }
    fprintf(out, ";\n\n");

    /* Laço para escrever as restrições de necessidade */
    for (int j = 0; j < nc; j++) {
        for (int i = 0; i < np; i++) {
            fprintf(out, "%dx%d", pills[i].composition_for_pills[j], i + 1);
            if (i < np - 1) 
                fprintf(out, " + ");
        }
        fprintf(out, " >= %d;\n", components[j].diary_quantity_needed);
    }
    fprintf(out, "\n");

    /* Laço para escrever as restrições de limite */
    if (k > 0) {
        for (int m = 0; m < k; m++) {
            int comp_idx = k_limits[m].comp_index - 1; 
            for (int i = 0; i < np; i++) {
                fprintf(out, "%dx%d", pills[i].composition_for_pills[comp_idx], i + 1);
                if (i < np - 1) 
                    fprintf(out, " + ");
            }
            fprintf(out, " <= %d;\n", k_limits[m].limit);
        }
        fprintf(out, "\n");
    }

    /* Laço final para a declaração de variáveis inteiras */
    fprintf(out, "int ");
    for (int i = 0; i < np; i++) {
        fprintf(out, "x%d", i + 1);
        if (i < np - 1) 
            fprintf(out, ", ");
    }
    fprintf(out, ";\n");
}

void destroy_components_pills (int np, Components *components, Pills *pills, K_limits *k_limits) 
{
    /* Laço para liberar a memória alocada para a composição de cada comprimido */
    for (int i = 0; i < np; i++) 
        free(pills[i].composition_for_pills);
    free(components);
    free(pills);
    free(k_limits);
}
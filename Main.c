#include "Entry_lp_solve.h"

int main () 
{
    /* Leitura inicial da quantidade de componentes e comprimidos */
    int number_components, number_pills;
    if (scanf("%d %d", &number_components, &number_pills) != 2) {
        fprintf(stderr, "Erro ao ler numero de componentes e comprimidos\n");
        return EXIT_FAILURE;
    }

    /* Alocação de array de structs e leitura para os dados dos componentes e comprimidos */
    Components *components = malloc(number_components * sizeof(Components));
    if(components == NULL) {
        printf("Erro ao alocar memória para os componentes\n");
        return 1;
    }

    Pills *pills = malloc(number_pills * sizeof(Pills));
    if(pills == NULL) {
        printf("Erro ao alocar memória para os comprimidos\n");
        free(components);
        return 1;
    }
    read_components_pills(number_components, number_pills, components, pills);

    /* Leitura do limite K */
    int k;
    if (scanf("%d", &k) != 1) {
        fprintf(stderr, "Erro ao ler a quantidade de limites\n");
        destroy_components_pills(number_pills, components, pills, NULL);
        return EXIT_FAILURE; 
    }

    /* Alocação de array de structs e leitura para os limites dos componentes */
    K_limits *comp_limits = malloc(k * sizeof(K_limits));
    if(comp_limits == NULL) {
        printf("Erro ao alocar memória para os limites dos componentes\n");
        free(components);
        free(pills);
        return 1;
    }
    read_limits(k, comp_limits);

    /* Criação do arquivo de entrada para o lp_solve */
    FILE *archive = fopen("Entry_for_solver.txt", "w");
    if (archive == NULL) {
        printf("Erro ao criar o arquivo\n");
        return 1;
    }

    /* Cria o formato lp_solve no arquivo, salva e libera a memória das structs */
    create_lp_format(archive, number_components, number_pills, k, components, pills, comp_limits);
    fclose(archive);
    destroy_components_pills(number_pills, components, pills, comp_limits);

    return 0;
}
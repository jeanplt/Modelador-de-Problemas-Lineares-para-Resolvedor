#ifndef __ENTRY_LP_SOLVE__
#define __ENTRY_LP_SOLVE__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Struct para representar os componentes do problema do remédio. Possui o campo:
 * @var diary_quantity_needed: Quantidade diária necessária do componente.
*/
typedef struct {
    int diary_quantity_needed;
} Components;

/* Struct para representar os comprimidos do problema do remédio. Possui os campos:
 * @var composition_for_pills: Composição do comprimido para cada componente.
 * @var price: Preço do comprimido.
*/
typedef struct {
    int *composition_for_pills;
    int price;
} Pills;

/* Struct para representar os limites dos componentes do problema do remédio. Possui os campos:
 * @var comp_index: Índice do componente.
 * @var limit: Limite máximo de consumo do componente.
*/
typedef struct {
    int comp_index;
    int limit;
} K_limits;

/* Faz a leitura e processa os dados de necessidade diária dos componentes e composição dos comprimidos.
 * @param nc: Número de componentes.
 * @param np: Número de comprimidos.
 * @param components: Array de structs para armazenar os componentes e seus dados.
 * @param pills: Array de structs para armazenar os comprimidos e seus dados.
*/
void read_components_pills (int nc, int np, Components *components, Pills *pills);

/* Faz a leitura e processa os limites dos componentes que possuem esta restrição. 
 * @param k: Número de limites.
 * @param k_limits: Array de structs para armazenar os limites existentes.
*/
void read_limits (int k, K_limits *k_limits);

/* Cria o formato lp_solve a partir dos dados lidos das structs e inteiros e coloca no arquivo "Entry_for_solver.txt".
 * @param out: Ponteiro para o arquivo de saída com o formato lp_solve.
 * @param nc: Número de componentes.
 * @param np: Número de comprimidos.
 * @param k: Número de limites.
 * @param components: Array de structs para armazenar os componentes e seus dados.
 * @param pills: Array de structs para armazenar os comprimidos e seus dados.
 * @param k_limits: Array de structs para armazenar os limites existentes.
*/
void create_lp_format (FILE *out, int nc, int np, int k, Components *components, Pills *pills, K_limits *k_limits);

/* Libera a memória alocada para os arrays de structs e seus campos.
 * @param np: Número de comprimidos (usado para liberar a memória alocada para composição dos comprimidos).
 * @param components: Array de structs para armazenar os componentes e seus dados.
 * @param pills: Array de structs para armazenar os comprimidos e seus dados.
 * @param k_limits: Array de structs para armazenar os limites existentes.
*/
void destroy_components_pills (int np, Components *components, Pills *pills, K_limits *k_limits);

#endif // __ENTRY_LP_SOLVE__
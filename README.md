# Trabalho 01 - Modelagem e implementação por Programação Linear

# Autoria do software

    Autor:      Jean Pablo Lopes Teixeira
    GRR:        20224382
 
# Apresentação geral

    Este programa modular segue os parâmetros especificados pelo enunciado do 
    trabalho, com a presença de quatro arquivos, sendo um para o protótipo das 
    funções utilizadas no programa, outro para implementação destas funções, o
    arquivo principal e o compilador Make.

# Componentes

    Dos arquivos que compõem este programa modular, temos as seguintes 
    nomenclaturas e suas funções:

    # Entry_lp_solve.h e Entry_lp_solve.c: Representam a biblioteca e implementação 
    das definições gerais como estruturas de dados, leitura dos parâmetros de 
    entrada, carregar valores das estruturas de dados e criação do arquivo de 
    entrada para lp_solve.

    # Main.c: Arquivo principal do programa, que realiza as declarações das 
    variáveis que serão utilizadas pelas funções de Entry_lp_solve.h para gerar 
    o arquivo de saída compatível.

    # Makefile: Ferramenta de compilação do programa modular, com as funções
    'make' para compilar todo o programa e 'make clean' para remover os 
    executáveis e qualquer arquivo 'Entry_for_solve.txt' gerado.

# Estrutura de Dados

    Das estruturas de dados presentes neste programa modular, temos:

    # Components: Tratado como um vetor de structs, armazena somente a quantidade
    mínima diária de cada componente. Apesar de ter sido implementado somente
    com um campo, pode ser escalável para cenários futuros.

    # Pills: Além de ser tratado com um vetor de structs, apresenta um vetor
    que é a composição do comprimido especificado (índices desse vetor representam
    os respectivos índices dos componentes que formam a composição), bem como seu 
    valor para possível consulta.

    # K_limits: Tratado como um vetor de structs, armazena somente o índice do 
    componente que foi especificado na entrada e seu respectivo limite. índices
    de componentes que não foram mencionados na entrada não entram nessa struct.

# Modularização

    A modularidade deste programa é obtida através dos seguintes arquivos que 
    estão interligados pelas suas bibliotecas de protótipos:

    # Módulo principal: Em Main.c, são lidas as quantidades de componentes e 
    comprimidos do problema (sempre com verifcações na função 'scanf' para evitar 
    possíveis erros no programa), seguida das alocações de memórias para as structs 
    (também são verificadas para ter certeza que não terão erros), para então serem 
    chamadas as funções de Entry_lp_solve.h para manipular estas estruturas com um 
    arquivo aberto, depositar os dados formatados nesse arquivo e salvá-lo para
    entregar o arquivo final do programa.

    # Módulo de formatação: A partir da biblioteca Entry_lp_solve.h, são implementadas
    suas funções em Entry_lp_solve.c, dos quais fazem a leitura dos componentes e preço
    dos comprimidos, e também realizam a leitura dos limites dos componentes. Após este
    processo, é feito a formatação dos dados armazenados para o arquivo 
    'Entry_for_solve.txt', e após sucedida esta ação, será utilizada a função para limpar
    a memória gasta pelas estruturas de dados do programa, sendo este percursos executado
    através da Main.c. 
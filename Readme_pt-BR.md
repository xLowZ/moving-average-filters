# Filtros de Média Móvel  

Este repositório fornece implementações de dois filtros de média móvel para suavização de sinais em sistemas embarcados:  

- **Filtro de Média Móvel Simples (SMA - Simple Moving Average)**: Um filtro básico que mantém uma janela de tamanho fixo com os valores anteriores.  
- **Filtro de Média Móvel Exponencial (EWMA - Exponential Moving Average)**: Um filtro de média ponderada onde amostras mais recentes têm maior importância.  

Ambos os filtros são implementados de forma modular, permitindo que os usuários escolham a abordagem mais adequada para sua aplicação.  

## Características  

- **Compatível com C89 (extensões GNU)**  
- **Dois métodos de filtragem**: Média Móvel Simples (SMA) e Média Móvel Exponencial (EWMA)  
- **Uso de instâncias estáticas em vez de alocação dinâmica**  
- **Parâmetros configuráveis**:  
  - `FILTER_WINDOW_SIZE`: Define o número de amostras para o filtro SMA (deve ser uma potência de 2 para permitir otimizações bitwise e melhorar o desempenho).  
  - `MAX_FILTERS`: Limita o número de instâncias de filtros simultâneas.  
  - `ADC_RES`: Resolução do ADC do dispositivo (em bits), que deve ser definida pelo usuário. Esse valor é usado internamente para determinar o tipo adequado de acumulador e evitar overflow no filtro SMA.  

## Arquivos Principais  

- `sma_filter.c/h` - Filtro SMA com gerenciamento baseado em instâncias.  
- `sma_fnc.c/h` - Função SMA independente (não requer instâncias).  
- `ewma_filter.c/h` - Filtro EWMA com gerenciamento baseado em instâncias.  
- `ewma_fnc.c/h` - Função EWMA independente (não requer instâncias).  
- `fconfig.h` - Arquivo de configuração dos parâmetros dos filtros.  

## Arquivos de Teste  

- `MovAvg_tests.ino` - Arquivo de teste adicional para Arduino Uno (Atmega328p) que inclui todas as implementações de filtros ao mesmo tempo (adaptado).  
  - Modos adicionais de teste usando um circuito com um potenciômetro (veja o exemplo na pasta `Circuit`).  
  - Possui algumas `#defines` para seleção e variáveis globais para os testes:  
    - `PLOT`: Formata a saída para melhor visualização no Serial Plotter.  
    - `VALS`: Formata a saída para melhor legibilidade no Serial Monitor.  
    - `TESTS`: Executa testes de desempenho e mede o tempo de execução.  
- `sma_tests.c` - Arquivo de testes para o filtro SMA.  
- `ewma_test.c` - Arquivo de testes para o filtro EWMA.  

Exemplo:
```bash
gcc -std=gnu89 -O0 sma_tests.c sma_filter.c -o sma_tests
```

## Uso  

Os usuários podem selecionar o método de filtragem desejado incluindo os headers correspondentes e chamando as funções apropriadas. O arquivo de teste do Arduino (`MovAvg_tests.ino`) demonstra todos os filtros disponíveis, permitindo que os usuários decidam qual melhor atende às suas necessidades.  

## Licença  

Este projeto é open-source e está disponível sob a **Licença MIT**.  

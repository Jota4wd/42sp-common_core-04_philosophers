
# Philosophers

_Este projeto foi criado como parte do currículo da 42 por jose-cad_

----------

## 📖 Descrição

O **Philosophers** é uma implementação do clássico problema de sincronização "Jantar dos Filósofos", proposto por Edsger Dijkstra em 1965. Este projeto explora conceitos fundamentais de programação concorrente, sincronização de threads/processos e prevenção de deadlocks e data races.

Imagine filósofos sentados numa mesa redonda, que precisam alternar entre pensar, comer e dormir. O desafio: eles precisam de dois garfos para comer, mas há apenas um garfo entre cada par de filósofos. Como garantir que ninguém morra de fome sem causar deadlocks?

### 🎯 Objetivos do Projeto

-   Compreender programação concorrente com threads e processos
-   Dominar mecanismos de sincronização (mutexes e semáforos)
-   Prevenir condições de corrida (data races) e deadlocks
-   Implementar monitoramento preciso de estados
-   Trabalhar com temporização em microssegundos
-   Entender diferenças entre threads (parte obrigatória) e processos (bônus)

----------

## 🧠 Conceitos Aprendidos

### 1. **Threads e Concorrência**

-   **pthread_create**: Criação e gerenciamento de threads
-   **pthread_join/detach**: Sincronização e cleanup de threads
-   **Paralelismo real**: Múltiplas threads executando simultaneamente
-   **Compartilhamento de memória**: Threads compartilham o mesmo espaço de endereçamento

### 2. **Mutexes (Parte Obrigatória)**

-   **pthread_mutex_lock/unlock**: Exclusão mútua para proteger recursos compartilhados
-   **Proteção de garfos**: Cada garfo é protegido por um mutex
-   **Prevenção de deadlock**: Ordem consistente de aquisição de locks
-   **Granularidade de locks**: Separar locks para diferentes recursos (garfos, impressão, estado)

### 3. **Semáforos (Parte Bônus)**

-   **sem_open/close**: Semáforos nomeados POSIX
-   **sem_wait/post**: Operações atômicas de decremento/incremento
-   **Contadores**: Representar quantidade de recursos disponíveis
-   **Sincronização entre processos**: Comunicação via semáforos compartilhados

### 4. **Processos (Parte Bônus)**

-   **fork()**: Criação de processos independentes
-   **Isolamento de memória**: Cada processo tem seu próprio espaço
-   **waitpid()**: Esperar por processos filhos
-   **kill()/SIGKILL**: Terminação de processos
-   **Comunicação via semáforos**: Única forma de sincronização entre processos

### 5. **Temporização Precisa**

-   **gettimeofday()**: Obter tempo em microssegundos
-   **usleep()**: Sleeps curtos e precisos
-   **Busy waiting otimizado**: Reduzir consumo de CPU enquanto espera
-   **Timestamps**: Calcular tempo decorrido desde eventos

### 6. **Prevenção de Problemas**

-   **Deadlock**: Ordenação de aquisição de recursos
-   **Starvation**: Garantir que todos comam eventualmente
-   **Data Races**: Proteger todas as leituras/escritas compartilhadas
-   **Race conditions**: Sincronização adequada de checagens de estado

----------

## ✨ Funcionalidades

### Parte Obrigatória (philo)

✅ **Threads**: Cada filósofo é uma thread separada
✅ **Mutexes**: Cada garfo protegido por mutex
✅ **Monitoramento**: Thread separada detecta mortes em até 10ms
✅ **Estados sincronizados**: Proteção de last_meal com mutex
✅ **Prevenção de deadlock**: Ordem de aquisição de garfos (endereço de memória)
✅ **Logs coloridos**: Visualização clara do estado de cada filósofo
✅ **Caso especial**: Tratamento para 1 filósofo (morre com 1 garfo)

### Parte Bônus (philo_bonus)

🎁 **Processos**: Cada filósofo é um processo independente
🎁 **Semáforos**: Pool de garfos representado por semáforo
🎁 **Limite de concorrência**: Máximo N-1 filósofos comendo simultaneamente
🎁 **Monitor interno**: Thread de morte dentro de cada processo
🎁 **Sincronização robusta**: Múltiplos semáforos para diferentes propósitos
🎁 **Cleanup completo**: sem_unlink para remover semáforos nomeados

----------

## 🛠️ Compilação e Execução


### Compilar Parte Obrigatória

bash
```bash
cd philo
make
```
### Compilar Parte Bônus

bash
```bash
cd philo_bonus
make
```

### Executar

bash

```bash
# Formato: ./philo número_filósofos tempo_morrer tempo_comer tempo_dormir [vezes_que_deve_comer]
# Todos os tempos em milissegundos
# Não testar com mais de 200 filósofos
# Não testar com tempos inferiores a 60

# Parte Obrigatória
./philo 5 800 200 200        # 5 filósofos, ninguém morre
./philo 5 800 200 200 7      # Para após cada filósofo comer 7 vezes
./philo 4 310 200 100        # Teste difícil - ninguém deve morrer

# Parte Bônus
./philo_bonus 5 800 200 200
./philo_bonus 4 410 200 200
```

### Limpar

bash

```bash
make clean   # Remove objetos
make fclean  # Remove objetos e executável
make re      # Recompila do zero
```

----------
### Interpretando os Logs

Cada linha segue o formato: `timestamp filósofo_id ação`

**Cores**:
- 🟣 **Magenta**: has taken a fork
- 🟡 **Amarelo**: is eating
- 🔵 **Azul**: is sleeping
- 🟢 **Verde**: is thinking
- 🔴 **Vermelho**: died

**Exemplo de saída**:
```
0 1 has taken a fork
0 1 has taken a fork
0 1 is eating
0 3 has taken a fork
0 3 has taken a fork
0 3 is eating
200 1 is sleeping
200 3 is sleeping
...
```
### Verificando Vazamentos

**Divirta-se testando diferentes cenários e tentando quebrar a sincronização!** 🎯

---

## 🏗️ Arquitetura do Projeto
```
philosophers/
├── philo/                    # Parte Obrigatória (threads + mutexes)
│   ├── includes/
│   │   └── philo.h
│   ├── srcs/
│   │   ├── main.c           # Entry point
│   │   ├── parsing.c        # Validação de argumentos
│   │   ├── init.c           # Inicialização de estruturas
│   │   ├── simulation.c     # Controle da simulação
│   │   ├── philosopher.c    # Rotina principal do filósofo
│   │   ├── monitor.c        # Thread de monitoramento de mortes
│   │   ├── actions.c        # Comer, dormir, pensar
│   │   ├── state.c          # Gerenciamento de estado compartilhado
│   │   ├── time.c           # Funções de temporização
│   │   └── io.c             # Impressão segura de mensagens
│   └── Makefile
│
└── philo_bonus/             # Parte Bônus (processos + semáforos)
    ├── includes/
    │   └── philo_bonus.h
    ├── srcs/
    │   ├── main_bonus.c      # Entry point
    │   ├── parsing_bonus.c   # Validação de argumentos
    │   ├── simulation_bonus.c # Rotina do filósofo
    │   ├── process_bonus.c   # Gerenciamento de processos
    │   ├── actions_bonus.c   # Ações do filósofo
    │   ├── time_bonus.c      # Funções de tempo
    │   ├── utils_bonus.c     # Utilidades e prints
    │   └── clean_bonus.c     # Limpeza de recursos
    └── Makefile
```

----------

## 🔧 Decisões Técnicas e Algoritmos

### 1. **Prevenção de Deadlock: Ordenação de Locks**

**Problema**: Se todos os filósofos pegarem o garfo da esquerda simultaneamente, deadlock!
**Solução (philo)**: Ordenar aquisição de mutexes por endereço de memória:
**Vantagem**: Elimina deadlocks completamente - todos seguem a mesma ordem global.

### 2. **Detecção de Morte: Thread Monitor Dedicada**

**Problema**: Como detectar morte em até 10ms sem sobrecarregar cada thread?
**Solução**: Thread monitor separada que checa periodicamente:
**Vantagem**: Centraliza lógica de morte, checa frequentemente sem impactar performance.

### 3. **Bônus: Limitação de Concorrência com Semáforos**

**Problema**: Com N filósofos e N garfos, até N filósofos podem tentar comer. Isso pode causar starvation.
**Solução**: Limitar a N-1 filósofos comendo simultaneamente:
**Vantagem**: Garante que sempre há garfos disponíveis, previne starvation.

### 4. **Temporização Precisa: Busy Waiting Otimizado**

**Problema**: `usleep()` não é preciso o suficiente para tempos curtos.
**Solução**: Hybrid approach com sleeps adaptativos:
**Vantagem**: Reduz CPU usage enquanto mantém precisão para tempos curtos.

### 5. **Bônus: Monitor de Morte Interno ao Processo**

**Problema**: Com processos, não há memória compartilhada para monitorar.
**Solução**: Cada processo cria sua própria thread monitora:
**Vantagem**: Cada processo se auto-monitora, não precisa de IPC complexo.

### 6. **Sincronização de Prints**

**Problema**: Múltiplas threads/processos imprimindo causam mensagens entrelaçadas.
**Solução (philo)**: Mutex de impressão:
**Solução (philo_bonus)**: Semáforo de impressão:


### 7. **Offset Inicial para Evitar Contenção**

**Problema**: Todos os filósofos começam ao mesmo tempo → todos tentam pegar garfos juntos.
**Solução**: Filósofos pares esperam um pouco:
**Vantagem**: Espalha tentativas de aquisição de garfos, melhora performance.

---

----------

## 📚 Conceitos Teóricos

### O Problema Original

Proposto por Edsger Dijkstra, ilustra desafios de sincronização:

-   **Deadlock**: Todos esperam por recursos que nunca serão liberados
-   **Starvation**: Alguns nunca conseguem recursos
-   **Race Conditions**: Leituras/escritas simultâneas causam inconsistência

### Threads vs Processos

Aspecto

Threads (philo)

Processos (philo_bonus)

**Memória**

Compartilhada

Isolada

**Sincronização**

Mutexes

Semáforos

**Overhead**

Baixo

Alto (cada fork copia memória)

**Isolamento**

Baixo (crash afeta todos)

Alto (crash afeta só 1)

**Comunicação**

Direta (variáveis)

IPC (semáforos)

**Uso Real**

Servidores, GUIs

Browsers (cada tab), workers

### Mutexes vs Semáforos

**Mutex**: Exclusão mútua binária (locked/unlocked)

-   Conceito: Somente quem tranca pode destravar
-   Uso: Proteger seções críticas
-   Exemplo: Garfo (só 1 filósofo por vez)

**Semáforo**: Contador atômico

-   Conceito: Qualquer um pode incrementar/decrementar
-   Uso: Contar recursos disponíveis, limitar concorrência
-   Exemplo: Pool de N garfos, limite de N-1 comendo

----------

## ⚠️ Observações Importantes

-   **Precisão de tempo**: A diferença entre vida e morte está em milissegundos
-   **Proteção total**: TODA leitura/escrita compartilhada precisa de lock/semáforo
-   **Ordem de locks**: Consistência é crítica para evitar deadlocks
-   **Monitor thread**: Deve checar frequentemente (1ms) mas sem sobrecarregar CPU
-   **Cleanup**: Sempre destruir mutexes e dar unlink em semáforos

----------

_Explore, teste cenários extremos e observe como pequenas mudanças afetam a sincronização. Este projeto é uma porta de entrada para o fascinante mundo da programação concorrente!_ 🧵🍝

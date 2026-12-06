
# Philosophers

_Este projeto foi criado como parte do currículo da 42 por jose-cad_

O clássico "Jantar dos Filósofos" de Dijkstra: filósofos sentados numa mesa redonda alternam entre comer, dormir e pensar. Para comer, cada um precisa de dois garfos, mas há só um garfo entre cada par de vizinhos. O desafio é que ninguém morra de fome, sem deadlock e sem data race.

- **`philo/`** (obrigatória): cada filósofo é uma **thread**; cada garfo é protegido por um **mutex**.
- **`philo_bonus/`** (bônus): cada filósofo é um **processo**; os garfos ficam no meio da mesa e são contados por um **semáforo**.

## Como compilar

```bash
cd philo && make          # gera ./philo
cd philo_bonus && make    # gera ./philo_bonus
```

`make clean` remove os objetos, `make fclean` remove também o executável e `make re` recompila do zero.

## Como usar

```bash
./philo número_de_filósofos tempo_para_morrer tempo_para_comer tempo_para_dormir [refeições_mínimas]
```

Tempos em milissegundos. O último argumento é opcional: se informado, a simulação para quando todos tiverem comido pelo menos essa quantidade de vezes. O `philo_bonus` recebe os mesmos argumentos.

Cada mudança de estado aparece numa linha `tempo_em_ms filósofo ação`:

```
0 1 has taken a fork
0 1 has taken a fork
0 1 is eating
200 1 is sleeping
400 1 is thinking
...
810 3 died
```

## Testes da avaliação

| Comando | Esperado |
|---|---|
| `./philo 1 800 200 200` | pega um garfo e morre aos 800 ms |
| `./philo 5 800 200 200` | ninguém morre |
| `./philo 5 800 200 200 7` | ninguém morre; para quando todos comeram 7 vezes |
| `./philo 4 410 200 200` | ninguém morre |
| `./philo 4 310 200 100` | um filósofo morre |
| `./philo 2 310 200 100` | um morre, e o aviso sai em até 10 ms da morte |

Os mesmos testes valem para o `./philo_bonus`. A régua pede no máximo 200 filósofos e tempos de pelo menos 60 ms.

Para conferir vazamentos e data races:

```bash
valgrind --leak-check=full ./philo 5 800 200 200 7
valgrind --tool=helgrind ./philo 5 800 200 200 7
valgrind --tool=drd ./philo 5 800 200 200 7
valgrind --leak-check=full ./philo_bonus 5 800 200 200 7
```

Os três dão 0 erros no `philo`. No `philo_bonus`, o memcheck também dá 0 bytes vazados.

> **Aviso esperado do helgrind no bônus:** ao rodar `valgrind --tool=helgrind ./philo_bonus ...`, aparece `Bug in libpthread: sem_wait succeeded on semaphore without prior sem_post`. Não é data race nem leak. O helgrind analisa cada processo separadamente: o processo principal espera num semáforo que é liberado por um filósofo, que é **outro processo**, e o helgrind não enxerga esse `sem_post`. O semáforo funciona corretamente; a própria mensagem atribui o problema à libpthread, não ao programa.

## Como funciona, em poucas palavras

- **Sem deadlock (philo):** todo filósofo pega primeiro o garfo de "menor número". Assim nunca se forma um círculo em que cada um espera o garfo do vizinho.
- **Sem deadlock (bônus):** um semáforo de "cadeiras" deixa no máximo metade dos filósofos disputarem os garfos ao mesmo tempo, então quem senta sempre encontra dois garfos livres.
- **Ninguém passa fome:** no início, os filósofos pares esperam a primeira rodada. Com número ímpar de filósofos, quem acabou de comer pensa um pouco antes de voltar à mesa, dando a vez ao vizinho mais faminto.
- **Morte detectada a tempo:** um monitor confere o tempo desde a última refeição de cada filósofo e anuncia a morte em menos de 10 ms. A refeição só começa protegida pelo mesmo lock que o monitor usa, então ninguém começa a comer depois de morto.
- **Saída limpa:** as mensagens passam por um lock de impressão e nada é impresso depois do `died`.
- **Bônus:** o processo principal não é filósofo; ele só cria os filhos, espera o fim (uma morte ou todos satisfeitos) e encerra e recolhe todos, sem deixar órfãos nem semáforos em `/dev/shm`.

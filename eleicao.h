/* eleicao.h - constantes, struct e prototipos */
#ifndef ELEICAO_H
#define ELEICAO_H

/* da pra mudar na hora de compilar com -D, serve pra testar com o exemplo */
#ifndef NUM_ESTADOS
#define NUM_ESTADOS 27
#endif
#ifndef NUM_CANDIDATOS
#define NUM_CANDIDATOS 5
#endif
#ifndef NUM_ZONAS
#define NUM_ZONAS 20
#endif
#define TAM_NOME 50
#define TAM_LINHA 256
#define VOTO_PENDENTE (-1)
#define VOTOS_MAXIMO 1000000000

typedef struct {
    char estados[NUM_ESTADOS][TAM_NOME];
    char candidatos[NUM_CANDIDATOS][TAM_NOME];
    int numeros[NUM_CANDIDATOS];
    int votos[NUM_ESTADOS][NUM_CANDIDATOS][NUM_ZONAS];
    int qtdEstados, qtdCandidatos, votosIniciados;
} Eleicao;

int lerLinha(char *buf);                       /* buf tem TAM_LINHA bytes, retorna 0 no fim da entrada */
int lerInt(const char *s, int *out);
int confirmarEncerramento(const char *operacao);
void exibirMenu(void);
void inicializarVotos(Eleicao *e);
void inicializarEleicao(Eleicao *e);
void cadastrar(Eleicao *e, int candidato);     /* 1 = candidato, 0 = estado */
void listar(const Eleicao *e, int candidato);
int buscarCandidato(const Eleicao *e, int numero);
int cadastrosCompletos(const Eleicao *e);
void registrarVotos(Eleicao *e);
void consultarVotosZona(const Eleicao *e);
long long calcularTotalCandidatoEstado(const Eleicao *e, int estado, int cand);
long long calcularTotalCandidatoGeral(const Eleicao *e, int cand);
double calcularPercentual(long long parte, long long total);
int zonaEstaCompleta(const Eleicao *e, int estado, int zona);
int contarZonasCompletas(const Eleicao *e, int estado);
int cuboEstaCompleto(const Eleicao *e);
int identificarLider(const long long totais[], int n, int *empate);
int verificarSegundoTurno(long long totalVotos, long long votosLider);
void resultadoPorEstado(const Eleicao *e);
void mostrarResultadoEstado(const Eleicao *e, int estado);
void mostrarResultadoGeral(const Eleicao *e);
void mostrarProgresso(const Eleicao *e);

#endif

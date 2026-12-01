/* eleicao.c - funcoes do cubo eleitoral */
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "eleicao.h"

#define LINHA "--------------------------------------------------------------------------------"

/* leitura de dados */

/* le a linha com fgets e tira os espacos; retorna 0 se a entrada acabou */
int lerLinha(char *b)
{
    int c, n;

    if (!fgets(b, TAM_LINHA, stdin)) { b[0] = '\0'; return 0; }
    n = (int)strlen(b);
    if (n == 0 || b[n - 1] != '\n') while ((c = getchar()) != '\n' && c != EOF) ;
    while (n > 0 && isspace((unsigned char)b[n - 1])) b[--n] = '\0';
    for (c = 0; isspace((unsigned char)b[c]); c++) ;
    memmove(b, b + c, strlen(b + c) + 1);
    return 1;
}

/* transforma o texto em int, retorna 0 se nao for um numero valido */
int lerInt(const char *s, int *out)
{
    char *fim;
    long v;

    errno = 0;
    v = strtol(s, &fim, 10);
    if (!*s || errno || *fim || v < INT_MIN || v > INT_MAX) return 0;
    *out = (int)v;
    return 1;
}

/* S encerra (retorna 1), N continua (retorna 0) */
int confirmarEncerramento(const char *op)
{
    char r[TAM_LINHA];

    for (;;) {
        printf("Deseja encerrar o %s? (S/N): ", op);
        if (!lerLinha(r)) { puts(""); return 1; }
        if ((r[0] == 'S' || r[0] == 's') && !r[1]) return 1;
        if ((r[0] == 'N' || r[0] == 'n') && !r[1]) return 0;
        puts("Erro: resposta invalida. Digite S ou N.");
    }
}

/* primeiro campo: se der Enter vazio pergunta se quer sair */
static int primeiro(const char *p, const char *op, char *b)
{
    for (;;) {
        printf("%s", p);
        if (!lerLinha(b)) { puts(""); return 0; }
        if (b[0]) return 1;
        if (confirmarEncerramento(op)) { puts("Retornando ao menu..."); return 0; }
    }
}

/* le os outros campos */
static int campo(const char *p, char *b)
{
    printf("%s", p);
    if (lerLinha(b)) return 1;
    puts("");
    return 0;
}

/* le um inteiro entre min e max: 1 ok, 0 invalido, -1 fim da entrada */
static int pedirNum(const char *p, const char *nome, int *o, int min, int max)
{
    char l[TAM_LINHA];

    if (!campo(p, l)) return -1;
    if (!lerInt(l, o) || *o < min || *o > max) {
        printf("Erro: %s invalido (vazio, nao numerico ou fora do limite). Registro descartado.\n", nome);
        return 0;
    }
    return 1;
}

/* monta o percentual como texto, com virgula */
static const char *pct(long long p, long long t)
{
    static char b[4][16];
    static int k;
    char *s = b[k++ & 3], *d;

    snprintf(s, 16, "%.2f%%", calcularPercentual(p, t));
    if ((d = strchr(s, '.'))) *d = ',';
    return s;
}

/* menu e cadastros */

void exibirMenu(void)
{
    printf("\n========== CUBO ELEITORAL ==========\n1 - Cadastrar candidato\n2 - Cadastrar estado\n"
           "3 - Listar candidatos\n4 - Listar estados\n5 - Registrar votos\n6 - Consultar votos de uma zona\n"
           "7 - Resultado por estado\n8 - Resultado geral da eleicao\n9 - Progresso da apuracao\n0 - Sair\n"
           "===================================\nOpcao: ");
}

void inicializarVotos(Eleicao *e)
{
    int i, c, z;

    for (i = 0; i < NUM_ESTADOS; i++)
        for (c = 0; c < NUM_CANDIDATOS; c++)
            for (z = 0; z < NUM_ZONAS; z++) e->votos[i][c][z] = VOTO_PENDENTE;
}

void inicializarEleicao(Eleicao *e)
{
    memset(e, 0, sizeof *e);
    inicializarVotos(e);
}

int buscarCandidato(const Eleicao *e, int numero)
{
    int i;

    for (i = 0; i < e->qtdCandidatos; i++)
        if (e->numeros[i] == numero) return i;
    return -1;
}

int cadastrosCompletos(const Eleicao *e)
{
    return e->qtdEstados == NUM_ESTADOS && e->qtdCandidatos == NUM_CANDIDATOS;
}

/* opcoes 1 e 2 (candidato pede numero e nome, estado so o nome) */
void cadastrar(Eleicao *e, int cand)
{
    int *q = cand ? &e->qtdCandidatos : &e->qtdEstados, max = cand ? NUM_CANDIDATOS : NUM_ESTADOS, n = 0;
    char (*nomes)[TAM_NOME] = cand ? e->candidatos : e->estados, l[TAM_LINHA], nome[TAM_LINHA];

    if (e->votosIniciados) { puts("Erro: cadastros nao podem ser alterados depois do primeiro lancamento de votos."); return; }
    if (*q >= max) { puts("Todos os cadastros ja foram feitos."); return; }
    while (*q < max) {
        if (!primeiro(cand ? "Numero eleitoral (Enter para encerrar): " : "Nome do estado (Enter para encerrar): ",
                      "cadastro", l)) return;
        if (cand) {
            if (!lerInt(l, &n) || n < 0) { puts("Erro: numero eleitoral invalido."); continue; }
            if (buscarCandidato(e, n) >= 0) { puts("Erro: numero eleitoral ja cadastrado."); continue; }
            if (!campo("Nome: ", nome)) return;
        } else strcpy(nome, l);
        if (!nome[0] || strlen(nome) >= TAM_NOME) { printf("Erro: nome vazio ou maior que %d caracteres. Nao cadastrado.\n", TAM_NOME - 1); continue; }
        strcpy(nomes[*q], nome);
        if (cand) { e->numeros[*q] = n; puts("Candidato cadastrado!"); }
        else printf("Estado cadastrado! ID: %d\n", *q);
        (*q)++;
    }
    printf("Limite de %d atingido. Cadastro encerrado.\n", max);
}

/* opcoes 3 e 4 */
void listar(const Eleicao *e, int cand)
{
    int i, q = cand ? e->qtdCandidatos : e->qtdEstados;

    if (!q) { puts("Nenhum cadastro encontrado."); return; }
    printf("\n%-8s %s\n", cand ? "NUMERO" : "ID", cand ? "CANDIDATO" : "ESTADO");
    for (i = 0; i < q; i++)
        printf("%-8d %s\n", cand ? e->numeros[i] : i, cand ? e->candidatos[i] : e->estados[i]);
}

/* calculos - os totais sao somados na hora, nao ficam guardados */

long long calcularTotalCandidatoEstado(const Eleicao *e, int estado, int cand)
{
    long long s = 0;
    int z;

    for (z = 0; z < NUM_ZONAS; z++)
        if (e->votos[estado][cand][z] != VOTO_PENDENTE) s += e->votos[estado][cand][z];
    return s;
}

long long calcularTotalCandidatoGeral(const Eleicao *e, int cand)
{
    long long s = 0;
    int i;

    for (i = 0; i < e->qtdEstados; i++) s += calcularTotalCandidatoEstado(e, i, cand);
    return s;
}

double calcularPercentual(long long parte, long long total)
{
    return total > 0 ? 100.0 * (double)parte / (double)total : 0.0;
}

int zonaEstaCompleta(const Eleicao *e, int estado, int zona)
{
    int c;

    for (c = 0; c < e->qtdCandidatos; c++)
        if (e->votos[estado][c][zona] == VOTO_PENDENTE) return 0;
    return 1;
}

int contarZonasCompletas(const Eleicao *e, int estado)
{
    int z, n = 0;

    for (z = 0; z < NUM_ZONAS; z++) n += zonaEstaCompleta(e, estado, z);
    return n;
}

int cuboEstaCompleto(const Eleicao *e)
{
    int i;

    if (!cadastrosCompletos(e)) return 0;
    for (i = 0; i < NUM_ESTADOS; i++)
        if (contarZonasCompletas(e, i) < NUM_ZONAS) return 0;
    return 1;
}

/* acha o mais votado (-1 se ninguem tem voto) e avisa se deu empate */
int identificarLider(const long long t[], int n, int *empate)
{
    int i, ld = -1;
    long long m = 0;

    for (i = 0; i < n; i++) if (t[i] > m) { m = t[i]; ld = i; }
    *empate = 0;
    for (i = 0; ld >= 0 && i < n; i++) if (i != ld && t[i] == m) *empate = 1;
    return ld;
}

/* retorna 1 se tem segundo turno (ninguem chegou em total/2 + 1) */
int verificarSegundoTurno(long long total, long long votosLider)
{
    return votosLider < total / 2 + 1;
}

/* votos */

void registrarVotos(Eleicao *e)
{
    char l[TAM_LINHA];
    int est, num, z, v, c = 0, r, antes;

    if (!cadastrosCompletos(e)) {
        printf("Erro: cadastre todos os %d estados (%d cadastrados) e os %d candidatos (%d cadastrados) antes de registrar votos.\n",
               NUM_ESTADOS, e->qtdEstados, NUM_CANDIDATOS, e->qtdCandidatos);
        return;
    }
    for (;;) {
        if (!primeiro("Estado (Enter para encerrar): ", "lancamento", l)) return;
        if (!lerInt(l, &est) || est < 0 || est >= e->qtdEstados) { puts("Erro: estado inexistente. Registro descartado."); continue; }
        r = pedirNum("Candidato (numero eleitoral): ", "candidato", &num, 0, INT_MAX);
        if (r > 0 && (c = buscarCandidato(e, num)) < 0) { puts("Erro: candidato nao cadastrado. Registro descartado."); r = 0; }
        if (r > 0) r = pedirNum("Zona: ", "zona", &z, 0, NUM_ZONAS - 1);
        if (r > 0) r = pedirNum("Votos: ", "quantidade de votos", &v, 0, VOTOS_MAXIMO);
        if (r < 0) return;
        if (r == 0) continue;
        antes = cuboEstaCompleto(e);
        e->votos[est][c][z] = v;                       /* troca o valor, nao soma */
        e->votosIniciados = 1;
        puts("Registro realizado!");
        if (!antes && cuboEstaCompleto(e)) {
            puts("Apuracao chegou a 100%! Todas as posicoes do cubo foram informadas.\nRetornando ao menu...");
            return;
        }
    }
}

void consultarVotosZona(const Eleicao *e)
{
    int est, z, c, v;
    long long t = 0;

    if (!e->qtdEstados || !e->qtdCandidatos) { puts("Erro: cadastre estados e candidatos primeiro."); return; }
    if (pedirNum("Estado: ", "estado", &est, 0, e->qtdEstados - 1) <= 0) return;
    if (pedirNum("Zona: ", "zona", &z, 0, NUM_ZONAS - 1) <= 0) return;
    printf("\nEstado %d - %s | Zona %d\n%-8s %-20s %s\n", est, e->estados[est], z, "NUMERO", "CANDIDATO", "VOTOS");
    for (c = 0; c < e->qtdCandidatos; c++) {
        v = e->votos[est][c][z];
        if (v == VOTO_PENDENTE) printf("%-8d %-20s pendente\n", e->numeros[c], e->candidatos[c]);
        else { printf("%-8d %-20s %d\n", e->numeros[c], e->candidatos[c], v); t += v; }
    }
    printf("Total ja informado nesta zona: %lld (%s)\n", t, zonaEstaCompleta(e, est, z) ? "zona completa" : "zona incompleta");
}

/* relatorios */

void mostrarResultadoEstado(const Eleicao *e, int s)
{
    long long t[NUM_CANDIDATOS], tot = 0;
    int c, k = contarZonasCompletas(e, s);

    if (!e->qtdCandidatos) { puts("Nenhum candidato cadastrado."); return; }
    for (c = 0; c < e->qtdCandidatos; c++) tot += t[c] = calcularTotalCandidatoEstado(e, s, c);
    printf("\n================ APURACAO POR ESTADO ================\nEstado: %d - %s\n"
           "Zonas completas: %d de %d | Apuracao: %s\n%-8s %-20s %15s %12s\n",
           s, e->estados[s], k, NUM_ZONAS, pct(k, NUM_ZONAS), "NUMERO", "CANDIDATO", "TOTAL DE VOTOS", "% DOS VOTOS");
    for (c = 0; c < e->qtdCandidatos; c++)
        printf("%-8d %-20s %15lld %12s\n", e->numeros[c], e->candidatos[c], t[c], pct(t[c], tot));
    printf("%.59s\n%-8s %-20s %15lld %12s\n", LINHA, "TOTAL", "", tot, pct(tot, tot));
}

void resultadoPorEstado(const Eleicao *e)
{
    int s;

    if (!e->qtdEstados) { puts("Nenhum estado cadastrado."); return; }
    if (pedirNum("Estado (ID): ", "estado", &s, 0, e->qtdEstados - 1) > 0) mostrarResultadoEstado(e, s);
}

void mostrarResultadoGeral(const Eleicao *e)
{
    long long t[NUM_CANDIDATOS], tot = 0;
    int c, i, emp, ld, k = 0, tz = e->qtdEstados * NUM_ZONAS, ok;

    if (!e->qtdCandidatos || !e->qtdEstados) { puts("Cadastre estados e candidatos para ver o resultado geral."); return; }
    for (i = 0; i < e->qtdEstados; i++) k += contarZonasCompletas(e, i);
    for (c = 0; c < e->qtdCandidatos; c++) tot += t[c] = calcularTotalCandidatoGeral(e, c);
    ok = k == tz;
    printf("\n===================== APURACAO GERAL =====================\nZonas completas no pais: %d de %d | Apuracao: %s\n"
           "%-8s %-20s %10s %13s %12s\n", k, tz, pct(k, tz), "NUMERO", "CANDIDATO", "% APURADO", "TOTAL VOTOS", "% DOS VOTOS");
    for (c = 0; c < e->qtdCandidatos; c++)
        printf("%-8d %-20s %10s %13lld %12s\n", e->numeros[c], e->candidatos[c], pct(k, tz), t[c], pct(t[c], tot));
    printf("%.64s\n%-8s %-20s %10s %13lld %12s\n", LINHA, "TOTAL", "", "", tot, pct(tot, tot));

    ld = identificarLider(t, e->qtdCandidatos, &emp);
    if (ld < 0) puts("\nAinda nao ha candidato mais votado: nenhum voto registrado.");
    else if (emp) {
        printf("\nEmpate na lideranca%s:\n", ok ? "" : " ate agora");
        for (c = 0; c < e->qtdCandidatos; c++)
            if (t[c] == t[ld]) printf("  %d - %s | Votos: %lld | Percentual: %s\n", e->numeros[c], e->candidatos[c], t[c], pct(t[c], tot));
    } else
        printf("\n%s: %d - %s\nVotos: %lld | Percentual: %s\n", ok ? "Mais votado" : "Mais votado ate agora",
               e->numeros[ld], e->candidatos[ld], t[ld], pct(t[ld], tot));

    printf("Situacao: ");
    if (!ok) puts("apuracao parcial; segundo turno indefinido.");
    else if (!tot) puts("apuracao completa, mas sem votos registrados; nao ha vencedor.");
    else if (!verificarSegundoTurno(tot, t[ld]))
        printf("%d - %s venceu no primeiro turno (maioria absoluta: %lld votos ou mais).\n", e->numeros[ld], e->candidatos[ld], tot / 2 + 1);
    else printf("nenhum candidato atingiu a maioria absoluta (minimo de %lld votos); havera segundo turno.\n", tot / 2 + 1);
}

void mostrarProgresso(const Eleicao *e)
{
    char r[TAM_NOME + 16];
    int i, k, tk = 0, tz = e->qtdEstados * NUM_ZONAS;

    if (!e->qtdEstados) { puts("Nenhum estado cadastrado."); return; }
    printf("\n====================== PROGRESSO DA APURACAO =====================\n%-26s %16s %16s %11s\n",
           "ESTADO", "ZONAS COMPLETAS", "ZONAS FALTANTES", "% APURADO");
    for (i = 0; i < e->qtdEstados; i++) {
        k = contarZonasCompletas(e, i);
        tk += k;
        snprintf(r, sizeof r, "%d - %s", i, e->estados[i]);
        printf("%-26s %16d %16d %11s\n", r, k, NUM_ZONAS - k, pct(k, NUM_ZONAS));
    }
    printf("%.72s\n%-26s %16d %16d %11s\n", LINHA, "GERAL", tk, tz - tk, pct(tk, tz));
}

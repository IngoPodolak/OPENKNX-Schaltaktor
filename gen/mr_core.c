/* Rasterrouter-Kern: Dijkstra auf 2 Lagen (0 = B.Cu, 1 = In2.Cu), 8 Richtungen, Lagenwechsel nur wo viaok.
   gcc -O3 -shared -fPIC -o mr_core.so mr_core.c */
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef struct { int32_t cost; int32_t node; } HE;
static HE *heap; static int hn, hcap;
static void hpush(int32_t c, int32_t n) {
    if (hn == hcap) { hcap *= 2; heap = realloc(heap, sizeof(HE) * hcap); }
    int i = hn++;
    while (i > 0) { int p = (i - 1) / 2; if (heap[p].cost <= c) break; heap[i] = heap[p]; i = p; }
    heap[i].cost = c; heap[i].node = n;
}
static HE hpop(void) {
    HE top = heap[0], last = heap[--hn];
    int i = 0;
    for (;;) {
        int l = 2 * i + 1, r = l + 1, m = i;
        int32_t mc = last.cost;
        if (l < hn && heap[l].cost < mc) { m = l; mc = heap[l].cost; }
        if (r < hn && heap[r].cost < mc) { m = r; }
        if (m == i) break;
        heap[i] = heap[m]; i = m;
    }
    heap[i] = last;
    return top;
}

/* blocked, src, dst: [2*H*W]; viaok: [H*W]; path: Ausgabe (Knotenindex), Rueckgabe Laenge oder -1.
   lcost[2]: Zusatzkosten je Schritt auf Lage 0/1 */
int route(int W, int H, const uint8_t *blocked, const uint8_t *viaok, const uint8_t *src, const uint8_t *dst,
          int32_t *path, int maxpath, int viacost, const int32_t *lcost, const uint8_t *pen) {
    int N = W * H, T = 2 * N;
    int32_t *dist = malloc(sizeof(int32_t) * T);
    int32_t *prev = malloc(sizeof(int32_t) * T);
    for (int i = 0; i < T; i++) { dist[i] = INT32_MAX; prev[i] = -1; }
    hcap = 1 << 16; hn = 0; heap = malloc(sizeof(HE) * hcap);
    for (int i = 0; i < T; i++) if (src[i]) { dist[i] = 0; hpush(0, i); }
    static const int dx[8] = {1, -1, 0, 0, 1, 1, -1, -1}, dy[8] = {0, 0, 1, -1, 1, -1, 1, -1};
    int found = -1;
    while (hn > 0) {
        HE e = hpop();
        int n = e.node;
        if (e.cost != dist[n]) continue;
        if (dst[n]) { found = n; break; }
        int l = n / N, c = n % N, y = c / W, x = c % W;
        const uint8_t *bl = blocked + l * N;
        for (int k = 0; k < 8; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || ny < 0 || nx >= W || ny >= H) continue;
            int nc = ny * W + nx;
            if (bl[nc] && !dst[l * N + nc]) continue;
            if (k >= 4 && (bl[y * W + nx] || bl[ny * W + x])) continue;
            int32_t nd = e.cost + (k < 4 ? 10 : 14) + lcost[l] + 8 * pen[l * N + nc];
            int nn = l * N + nc;
            if (nd < dist[nn]) { dist[nn] = nd; prev[nn] = n; hpush(nd, nn); }
        }
        if (viaok[c]) {
            int nn = (1 - l) * N + c;
            if (!blocked[nn] || dst[nn]) {
                int32_t nd = e.cost + viacost + 8 * pen[nn];
                if (nd < dist[nn]) { dist[nn] = nd; prev[nn] = n; hpush(nd, nn); }
            }
        }
    }
    int len = -1;
    if (found >= 0) {
        len = 0;
        for (int n = found; n >= 0 && len < maxpath; n = prev[n]) path[len++] = n;
    }
    free(dist); free(prev); free(heap);
    return len;
}

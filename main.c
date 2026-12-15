#include "DS.h"

int main()
{
	int n, m;
	scanf("%d%d", &n, &m);

	WeightedUF uf;
	uf_init(&uf, n * n + 2);          // Нэмэлт 2 хийсвэр оройг нэмнэ.

	int top = n * n;                  // TOP хийсвэр орой
	int bottom = n * n + 1;           // BOTTOM хийсвэр орой

	/* Нүд нээлттэй эсэхийг хадгалах хүснэгт (анх бүгд хаалттай) */
	char *open = (char *) calloc(n * n, sizeof(char));

	int dx[4] = {-1, 1, 0, 0};        // дээд, доод, зүүн, баруун
	int dy[4] = {0, 0, -1, 1};

	int answer = -1;
	int k;
	for (k = 1; k <= m; k++) {
		int x, y;
		if (scanf("%d%d", &x, &y) != 2)
			break;
		if (answer != -1)
			continue;             // Хариу олдсон: үлдсэн оролтыг уншаад өнгөрөөнө

		int id = x * n + y;
		if (!open[id]) {
			open[id] = 1;

			if (x == 0)
				uf_union(&uf, id, top);
			if (x == n - 1)
				uf_union(&uf, id, bottom);

			int d;
			for (d = 0; d < 4; d++) {
				int nx = x + dx[d];
				int ny = y + dy[d];
				if (nx < 0 || nx >= n || ny < 0 || ny >= n)
					continue;
				int nid = nx * n + ny;
				if (open[nid])
					uf_union(&uf, id, nid);
			}
		}

		if (uf_find(&uf, top) == uf_find(&uf, bottom))
			answer = k;
	}

	printf("%d\n", answer);

	free(open);
	free(uf.id);
	free(uf.sz);
	return 0;
}

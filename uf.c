#include "DS.h"

void uf_init(WeightedUF *p_uf, int n)
{
	p_uf->N = n;
	p_uf->id = (int *) malloc(sizeof(int) * n);
	p_uf->sz = (int *) malloc(sizeof(int) * n);	
	int i;
	for (i = 0; i < n; i++) {
		p_uf->id[i] = i;
		p_uf->sz[i] = 1;
	}
}

int uf_connected(WeightedUF *p_uf, int p, int q)
{
	return uf_find(p_uf, p) == uf_find(p_uf, q);
}

int uf_find(WeightedUF *p_uf, int p)
{
	/* Эхлээд үндсийг олно */
	int root = p;
	while (root != p_uf->id[root])
		root = p_uf->id[root];

	/* Зам агшаах: замын бүх оройг шууд үндэс рүү заалгана */
	while (p != root) {
		int next = p_uf->id[p];
		p_uf->id[p] = root;
		p = next;
	}
	return root;
}

void uf_union(WeightedUF *p_uf, int p, int q)
{
	int i = uf_find(p_uf, p);
	int j = uf_find(p_uf, q);
	if (i == j)
		return;

	/* Жижиг модыг том модны доор залгана */
	if (p_uf->sz[i] < p_uf->sz[j]) {
		p_uf->id[i] = j;
		p_uf->sz[j] += p_uf->sz[i];
	} else {
		p_uf->id[j] = i;
		p_uf->sz[i] += p_uf->sz[j];
	}
}

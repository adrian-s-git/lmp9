#include "gauss.h"
#include <stddef.h>

/*
 * 0 - sukces
 * 1 - zero na przekatnej (dzielenie przez zero)
 * 2 - zle rozmiary macierzy
 */
int eliminate(Matrix *mat, Matrix *b) {
	int n, k, i, j;
	double m;

	if (mat == NULL || b == NULL)
		return 2;
	if (mat->r != mat->c || mat->r != b->r || b->c != 1)
		return 2;

	n = mat->r;

	for (k = 0; k < n - 1; k++) {
		if (mat->data[k][k] == 0.0)
			return 1;

		for (i = k + 1; i < n; i++) {
			m = mat->data[i][k] / mat->data[k][k];
			mat->data[i][k] = 0.0;

			for (j = k + 1; j < n; j++) {
				mat->data[i][j] = mat->data[i][j] - m * mat->data[k][j];
			}
			b->data[i][0] = b->data[i][0] - m * b->data[k][0];
		}
	}

	if (mat->data[n - 1][n - 1] == 0.0)
		return 1;

	return 0;
}

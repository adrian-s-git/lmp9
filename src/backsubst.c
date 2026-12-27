#include "backsubst.h"
#include <stddef.h>
static double abs_val(double v) {
	return (v < 0.0) ? -v : v;
}

/**
 * Zwraca 0 - wsteczne podstawienie zakonczone sukcesem
 * Zwraca 1 - błąd dzielenia przez 0 (element na diagonali = 0)
 * Zwraca 2 - błąd nieprawidłowych rozmiarów macierzy
 */
int backsubst(Matrix *x, Matrix *mat, Matrix *b) {
	int i, j;

	if (x == NULL || mat == NULL || b == NULL)
		return 2;
	if (mat->r != mat->c || mat->r != b->r || x->r != mat->r)
		return 2;
	if (b->c != 1 || x->c != 1)
		return 2;

	for (i = mat->r - 1; i >= 0; i--) {
		double s = b->data[i][0];
		for (j = i + 1; j < mat->c; j++) {
			s -= mat->data[i][j] * x->data[j][0];
		}
		if (abs_val(mat->data[i][i]) < 1e-12) {
			return 1;
		}
		x->data[i][0] = s / mat->data[i][i];
	}

	return 0;
}

#include "gauss.h"
#include <stddef.h>

/*
 * 0 - sukces
 * 1 - zero na przekatnej (dzielenie przez zero)
 * 2 - zle rozmiary macierzy
 */
int eliminate(Matrix *mat, Matrix *b) {
        int n, k, i, j, max_row;
        double m, max_val, val, tmp_b;
        double *tmp_row;

        if (mat == NULL || b == NULL)
                return 2;
        if (mat->r != mat->c || mat->r != b->r || b->c != 1)
                return 2;

        n = mat->r;

        for (k = 0; k < n - 1; k++) {
                max_row = k;
                max_val = mat->data[k][k];
                if (max_val < 0.0)
                        max_val = -max_val;

                for (i = k + 1; i < n; i++) {
                        val = mat->data[i][k];
                        if (val < 0.0)
                                val = -val;
                        if (val > max_val) {
                                max_val = val;
                                max_row = i;
                        }
                }

                if (max_val == 0.0)
                        return 1;

                if (max_row != k) {
                        tmp_row = mat->data[k];
                        mat->data[k] = mat->data[max_row];
                        mat->data[max_row] = tmp_row;

                        tmp_b = b->data[k][0];
                        b->data[k][0] = b->data[max_row][0];
                        b->data[max_row][0] = tmp_b;
                }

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

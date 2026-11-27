#include <iostream>
#include <cmath>
#include <fstream>
using namespace std;

/*
Входной файл input.txt:
    -- n - количество уравнений в системе
    -- n строк из n чисел, отделенных пробелами. Они формируют матрицу системы размерности n x n
    -- строка из n чисел, отделенных пробелами. Она формирует вектор свободных членов.

Выходной файл output.txt:
    -- n чисел, отделенных пробелами, которые формируют вектор, являющийся решением системы.
    -- количество итераций, пртребовавшихся для решения.
*/

int main() {
  ifstream fin("input.txt");
  ofstream fout("output.txt"); 
  if (!fin.is_open()) cout << "File is not open" << endl;
  else {
    int n, i, j, k = 0;
    double eps = 1e-10, w = 0.5, norma = 1;
    fin >> n;
    double **A = new double *[n];
    for (i = 0; i < n; i++) {
      A[i] = new double[n];
    }
    double *X = new double[n];
    double *Xz = new double[n];
    double *B = new double[n];
    for (i = 0; i < n; i++) {
      for (j = 0; j < n; j++) {
        fin >> A[i][j];
      }
    }
    for (i = 0; i < n; i++) {
      fin >> B[i];
    }
    for (i = 0; i < n; i++) {
      Xz[i] = 0;
      X[i] = 0;
    }
    while (norma > eps) {
      k++;
      norma = 0;
      for (i = 0; i < n; i++)
      {
        X[i] = B[i];
        for (j = 0; j < n; j++)
        {
          if (i != j) {
            X[i] -= A[i][j] * X[j];
          }
        }
        X[i] /= A[i][i];
        X[i] = w * X[i] + (1 - w) * Xz[i];
        if (fabs(X[i] - Xz[i]) > norma) {
          norma = fabs(X[i] - Xz[i]);
        }
        Xz[i] = X[i];
      }
    }

    double check = 0;
    for (int i = 0; i < n; i++) {
      for (int j = 0; j < n; j++) {
        check += A[i][j] * X[j];
      }
      cout << fabs(check - B[i]) << endl;
      check = 0;
    }
    
    for (i = 0; i < n; i++) {
      fout << X[i] << " ";
    }
    fout << endl << k;
    for (i = 0; i < n; i++) {
      delete [] A[i];
    }
    delete [] A;
    delete [] X;
    delete [] Xz;
    delete [] B;
  }
  fin.close();
  fout.close();
}
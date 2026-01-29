#include <iostream>
using namespace std;

void print_matrix(int** matrix, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            cout << matrix[i][j] << " ";
        }
        cout << endl;
    }
}

int** generate_matrix(int size) {
    int** matrix = new int*[size];
    for (int i = 0; i < size; i++) {
        matrix[i] = new int[size];
        for (int j = 0; j < size; j++) {
            matrix[i][j] = rand();
        }
    }
    return matrix;
}

tuple<int**, int, int> max_norm_matrix(tuple<int**, int, int>* matrixs) {
    // matrix, size, norm
    int max_mat_index = 0;
    int max_norm = INT8_MIN;
    for (int i = 0; i < 3; i++) {
        if (get<2>(matrixs[i]) > max_norm) {
            max_norm = get<2>(matrixs[i]);
            max_mat_index = i;
        }
    }
    return make_tuple(get<0>(matrixs[max_mat_index]), get<1>(matrixs[max_mat_index]), max_norm);
}

int matrix_norm(int** matrix, int size) {
    int max = INT_MIN;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (matrix[i][j] > max) {
                max = matrix[i][j];
            }
        }
    }
    return max;
}

int main() {
    int size1 = rand() % 9 + 2;
    int size2 = rand() % 9 + 2;
    int size3 = rand() % 9 + 2;

    int** matrix1 = generate_matrix(size1);
    int** matrix2 = generate_matrix(size2);
    int** matrix3 = generate_matrix(size3);

    cout << "First matrix size: " << size1 << endl;
    print_matrix(matrix1, size1);
    cout << endl << "Second matrix size: " << size2 << endl;
    print_matrix(matrix2, size2);
    cout << endl << "Third matrix size: " << size3 << endl;
    print_matrix(matrix3, size3);

    int norm1 = matrix_norm(matrix1, size1);
    int norm2 = matrix_norm(matrix2, size2);
    int norm3 = matrix_norm(matrix3, size3);

    tuple<int**, int, int> matrices[3] = {
        make_tuple(matrix1, size1, norm1),
        make_tuple(matrix2, size2, norm2),
        make_tuple(matrix3, size3, norm3)
    };

    auto [max_matrix, max_size, max_norm] = max_norm_matrix(matrices);

    cout << "\nMatrix with maximum norm (" << max_norm << "):\n";
    print_matrix(max_matrix, max_size);

    for (int i = 0; i < size1; ++i) delete[] matrix1[i]; delete[] matrix1;
    for (int i = 0; i < size2; ++i) delete[] matrix2[i]; delete[] matrix2;
    for (int i = 0; i < size3; ++i) delete[] matrix3[i]; delete[] matrix3;

    return 0;
}
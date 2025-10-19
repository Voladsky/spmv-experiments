#ifndef __CONTAINERS_H
#define __CONTAINERS_H

#include <vector>
#include <initializer_list>

struct Triplet {
    size_t i;
    size_t j;
    double value;
};

class SparseMatrix {
public:
    SparseMatrix() {}
    SparseMatrix(size_t rows, size_t cols) : rows_(rows), cols_(cols) {}
    void add(Triplet t);
    size_t get_nnz() const { return data_.size(); }
    const std::vector<Triplet>& elements() const;
private:
    size_t rows_, cols_;
    std::vector<Triplet> data_;
};

class DenseVector {
public:
    DenseVector(size_t size = 0): data_(size) {}
    DenseVector(std::initializer_list<double> elements) : data_(elements) {}
    const double& operator[](size_t i) const;
    double& operator[](size_t i);
    size_t size() const;
private:
    std::vector<double> data_;
};

DenseVector operator*(const SparseMatrix& a, const DenseVector& x);

#endif // __CONTAINERS_H

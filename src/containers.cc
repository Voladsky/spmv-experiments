#include "containers.h"

void SparseMatrix::add(Triplet t) {
    data_.emplace_back(t);
}

const std::vector<Triplet>& SparseMatrix::elements() const {
    return data_;
}

const double& DenseVector::operator[](size_t i) const {
    return data_[i];
}

double& DenseVector::operator[](size_t i) {
    return data_[i];
}

size_t DenseVector::size() const {
    return data_.size();
}

DenseVector operator*(const SparseMatrix& a, const DenseVector& x) {
    DenseVector y(x.size());
    for (auto&& e: a.elements()) {
        y[e.i] += x[e.j] * e.value;
    }
    return y;
}

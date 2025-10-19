#include <benchmark/benchmark.h>
#include "containers.h"
#include <random>
#include <vector>

class SpMVFixture : public ::benchmark::Fixture {
public:
    void SetUp(const benchmark::State& state) override {
        size_t size = state.range(0);
        double density = state.range(1) / 100.0; // Convert percentage

        // Generate matrix and vector during setup
        matrix = generate_random_matrix(size, size, density);
        vector = generate_random_vector(size);
        result = DenseVector(size);
    }

    void TearDown(const benchmark::State&) override {
        // Clean up if needed
    }

    SparseMatrix generate_random_matrix(size_t rows, size_t cols, double density) {
        SparseMatrix mat(rows, cols);
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<double> value_dist(0.0, 1.0);

        size_t target_nnz = static_cast<size_t>(rows * cols * density);

        for (size_t i = 0; i < target_nnz; ++i) {
            size_t row = std::uniform_int_distribution<size_t>(0, rows - 1)(gen);
            size_t col = std::uniform_int_distribution<size_t>(0, cols - 1)(gen);
            mat.add({row, col, value_dist(gen)});
        }
        return mat;
    }

    DenseVector generate_random_vector(size_t size) {
        DenseVector vec(size);
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<double> dist(0.0, 1.0);

        for (size_t i = 0; i < size; ++i) {
            vec[i] = dist(gen);
        }
        return vec;
    }

protected:
    SparseMatrix matrix;
    DenseVector vector;
    DenseVector result;
};

// Now the benchmark only measures multiplication time
BENCHMARK_DEFINE_F(SpMVFixture, BM_SpMV_Only)(benchmark::State& state) {
    for (auto _ : state) {
        result = matrix * vector;
        benchmark::DoNotOptimize(result);
    }

    // Set counters
    state.SetBytesProcessed(
        static_cast<int64_t>(state.iterations()) *
        matrix.get_nnz() * sizeof(double)
    );
    state.counters["nnz"] = matrix.get_nnz();
    state.counters["density"] = state.range(1) / 100.0;
}

// Register benchmarks with different parameters
BENCHMARK_REGISTER_F(SpMVFixture, BM_SpMV_Only)
    ->Args({256, 1})    // size=256, density=1%
    ->Args({256, 5})    // size=256, density=5%
    ->Args({256, 10})   // size=256, density=10%
    ->Args({512, 1})
    ->Args({512, 5})
    ->Args({512, 10})
    ->Args({1024, 1})
    ->Args({1024, 5})
    ->Args({2048, 1})
    ->Args({4096, 1})
    ->Args({8192, 1})
    ->Args({16384, 1})
    ->Args({32768, 1})
    ->Args({65536, 1})
    ->Unit(benchmark::kMillisecond);

BENCHMARK_MAIN();

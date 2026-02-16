#include <iostream>
#include <chrono>
#include <iomanip>
#include "columndb/column.hpp"

using namespace columndb;

int main() {
    std::cout << "ColumnDB Performance Benchmark" << std::endl;
    std::cout << "==============================" << std::endl << std::endl;

    // Benchmark: Generate 10M rows
    std::cout << "Generating 10M rows..." << std::endl;
    auto gen_start = std::chrono::high_resolution_clock::now();

    Column col;
    col.name = "numbers";
    auto& col_vec = std::get<std::vector<int64_t>>(col.data);
    col_vec.reserve(10000000);

    for (int64_t i = 0; i < 10000000; ++i) {
        col_vec.push_back(i);
    }

    auto gen_end = std::chrono::high_resolution_clock::now();
    auto gen_duration = std::chrono::duration_cast<std::chrono::milliseconds>(gen_end - gen_start);

    std::cout << "Generated 10,000,000 rows in " << gen_duration.count() << " ms" << std::endl;
    std::cout << "Memory used: " << (col_vec.size() * sizeof(int64_t)) / (1024.0 * 1024.0) << " MB" << std::endl;
    std::cout << std::endl;

    // Benchmark: Sum operation
    std::cout << "Computing sum..." << std::endl;
    Ops ops;
    
    auto sum_start = std::chrono::high_resolution_clock::now();
    int64_t result = ops.sum(col);
    auto sum_end = std::chrono::high_resolution_clock::now();
    
    auto sum_duration = std::chrono::duration_cast<std::chrono::microseconds>(sum_end - sum_start);

    std::cout << "Sum result: " << result << std::endl;
    std::cout << "Sum computed in " << sum_duration.count() << " µs" << std::endl;
    std::cout << std::endl;

    // Throughput calculation
    double throughput = (10000000.0 / sum_duration.count()) * 1000000;
    std::cout << "Throughput: " << std::fixed << std::setprecision(2) 
              << throughput << " rows/sec" << std::endl;

    return 0;
}
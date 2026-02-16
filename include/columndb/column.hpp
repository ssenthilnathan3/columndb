#pragma once
#include <vector>
#include <string>
#include <variant>
#include <numeric>

namespace columndb {

    using ColumnData = std::variant<
        std::vector<int64_t>
    >;

    struct Column {
        std::string name;
        ColumnData data;
    };

    struct Table {
        std::string name;
        std::vector<Column> table;
    };

    struct Ops {
        int64_t sum(const Column& column) const {
            const auto& col_vec = std::get<std::vector<int64_t>>(column.data);
            return std::accumulate(col_vec.begin(), col_vec.end(), int64_t{0});
        }
    };
}

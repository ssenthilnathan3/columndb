### phase 1

- I need a generic column class, for a column we need the following attributes (my assumptions):
  - vectors
  - key-column or generic
    - this is relational thinking leaking in, in OLAP there is no primary. the columns are contiguous data arrays used for analytics.
  - type of column (int, str)

But I don't want to jump into a generic column in Phase 1. We'll support only int type so, Column will be of type <int64_t> and there will be one column, contiguous memory which is immutable after load.

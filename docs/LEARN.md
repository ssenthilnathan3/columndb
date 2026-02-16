# columnar storage?

## intro

to put simply: data is stored in column wise instead of row-wise

but tbh it is hard to imagine at first but, the intention is to remove the unneccessary data that comes along with the query when a particular info is retrieved.

for example, 
```SELECT * FROM table WHERE id = 2``` 
fetches all the records that are associated to this condition. for transactional use cases such as banking, ERP systems this method is incredibly fast.

but for analytical queries such as, 
```SELECT SUM(salary)```, 
the CPU also loads unrelated columns such as city, phone number, etc.., (if it exists ofc).

this increases the bandwidth and cache memory to use unrelated data.

## mem layout

storing column-wise implies that the storage engine stores the values for a single attribute and stores them contiguously. if we breakdown into columns and look for the data layout, it looks like this

IDs contiguous: ```[ 1, 2, 3 ]```
Cities contiguous: ```[ "ny", "sf", "ny" ]```
Salaries contiguous: ```[ 100, 200, 150 ]```

As a flat sequence of bytes, these blocks are stored sequentially (often in separate files or distinct memory pages depending on the architecture):

```[ 1, 2, 3, "ny", "sf", "ny", 100, 200, 150 ]```

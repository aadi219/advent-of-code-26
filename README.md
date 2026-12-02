

## day-01
### task-01
- could've just sorted but didn't feel like it so went for a 3*n solution to warm up
- stored a map (id->frequency) and an array storing top 3 modal ids
- iterated over each id, updated the map and modal ids if freqency increased.

### task-02
- task 1 solution wasn't really adaptable to least common inputs so ended up using frequency buckets
- instead of a (id->freq) map, used (freq->id) buckets with an inverse map to index into which bucket each id is in.
- since ids are processed one at a time and there's only one increment operation, at each step we just move an id from its bucket to the next one
- could've made it slightly better by also storing the index within the bucket of each id but instead i just linear searched to remove
- flatten the buckets and slice first 3 items to get least common ones since buckets are sorted implicitly


## day-02
### task-01
- store `roygbv` seq in arr/string for indexing.
- basic formula for calculating distance to next char: ((6 - curr_idx) + next_idx) % 6 with 0 = 6. probably a more elegant solution here but this was the first
thing i came up with.
- update distance as i read the file, storing current and next char until EOF

### task-02
- best order is always the same char, then furthest chars with as many repeats as possible. so take original seq, shift left and reverse to get priority `rvbgyo`.
- can't really evaluate result while iterating over input so instead keep a frequency count of each input.
- for each char that has an occurrence, total distance += (`count - 1`) * 6 + distance from prev encountered char in the priority order. finally add `r` + first found char
in priority input to account for first movement.
- formula seems sound but again, probably a more elegant way to write it

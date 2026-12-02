use std::io;
use std::{collections::HashMap, fs};

fn main() {
    let ids = read_input_from_file("/home/aadi/projects/advent-of-code-26/day01/input");
    let result = get_least_common_ids(ids);
    println!("{:?}", result);
    let mut product = 1;
    for id in result {
        product *= id
    }
    println!("product: {}", product);
}

fn get_most_common_ids(ids: Vec<u32>) -> [i32; 3] {
    let mut id_map: HashMap<u32, i32> = HashMap::new();
    let mut modal_ids: [i32; 3] = [-1, -1, -1];

    for id in ids {
        let mut new_count = 1;
        if id_map.contains_key(&id) {
            new_count = id_map.get(&id).unwrap().clone() + 1;
            id_map.insert(id.clone(), new_count);
        } else {
            id_map.insert(id.clone(), 1);
        }
        for i in 0..3 {
            if (modal_ids[i] < 0 || new_count > id_map.get(&(modal_ids[i] as u32)).unwrap().clone())
                && !modal_ids.contains(&(id.clone() as i32))
            {
                modal_ids[i] = id.clone() as i32;
                continue;
            }
        }
    }
    println!("{:?}", id_map);

    modal_ids.into()
}

fn get_least_common_ids(ids: Vec<u32>) -> Vec<u32> {
    let mut buckets: Vec<Vec<u32>> = Vec::new();
    let mut inverse_map: HashMap<u32, usize> = HashMap::new();
    // init bucket with freq=1
    buckets.push(Vec::new());

    for id in ids {
        let bucket_idx: usize = 0;
        if !inverse_map.contains_key(&id) {
            inverse_map.insert(id, 0);
            buckets[bucket_idx].push(id);
        } else {
            let current_bucket = inverse_map.get(&id).unwrap().clone();
            // remove from bucket
            if let Some(index) = buckets[current_bucket].iter().position(|&x| x == id) {
                buckets[current_bucket].swap_remove(index);
            }
            // update inverse map
            inverse_map.insert(id, current_bucket + 1);
            // add to next bucket
            if buckets.len() <= current_bucket + 1 {
                buckets.push(Vec::new());
            }
            buckets[current_bucket + 1].push(id);
        }
    }
    let flattened: Vec<u32> = buckets.iter().flatten().copied().collect();
    flattened[..3].to_vec()
}

fn read_input_from_file(file_path: &str) -> Vec<u32> {
    let contents = fs::read_to_string(file_path).unwrap();
    let items: Vec<u32> = contents
        .lines()
        .map(|line| line.parse::<u32>().unwrap())
        .collect();
    items
}

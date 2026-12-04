struct pair_hash {
    inline std::size_t operator()(const std::pair<size_t,size_t> & v) const {
        return v.first*31+v.second;
    }
};


size_t count_square_found(size_t x, size_t y, size_t square_size, std::unordered_set<std::pair<size_t, size_t>, pair_hash>& tree_set) {
    size_t count = 0;
    for (size_t i=x+1; i<square_size; i++) {
        // top right
        if (tree_set.find({i, y}) != tree_set.end()) {
            size_t distance=i-x;
            bool is_bot_left = tree_set.find({x, y+distance}) != tree_set.end();
            bool is_bot_right= tree_set.find({i, y+distance}) != tree_set.end();
            if (is_bot_left && is_bot_right) {
                count++;
            }
        }
    }
    return count;
}

AOC_DAY(Day03_1) {
    std::string line;
    std::size_t sum = 0;
    std::unordered_set<std::pair<size_t, size_t>, pair_hash> tree_set;
    size_t j=0;
    while (cin >> line) {
        for (size_t i = 0; i<line.size(); i++) {
            if (line[i] == '#')
            {
                tree_set.insert({i,j});
            }

        }
        j++;
    }
    size_t square_size = line.size();

    for (const auto& [x,y] : tree_set) {
        sum += count_square_found(x, y, square_size, tree_set);
    }

    return std::to_string(sum);
}


void count_rotated_square_found(size_t x, size_t y, size_t square_size, std::unordered_set<std::pair<size_t, size_t>, pair_hash>& tree_set, std::set<std::set<std::pair<size_t, size_t>>>& set_of_squares) {
    size_t count = 0;
    for (const auto& [x_candidate,y_candidate] : tree_set) {
        if (y_candidate < y)
            continue;
        if (y_candidate == y && x_candidate <= x)
            continue;
        if (y_candidate==y && x_candidate == x)
            continue;

        int x_distance = x_candidate-x;
        int y_distance = y_candidate-y;

        //check corner in front
        if (tree_set.find({x-y_distance, y+x_distance}) != tree_set.end()) {
            //check furthest corner
            if (tree_set.find({x-y_distance+x_distance, y+x_distance+y_distance}) != tree_set.end()) {
                set_of_squares.insert(std::set<std::pair<size_t, size_t>>{
                    {x, y},
                    {x_candidate, y_candidate},
                    {x-y_distance, y+x_distance},
                    {x-y_distance+x_distance, y+x_distance+y_distance}
                });
            }
        }
    }
}

AOC_DAY(Day03_2) {
    std::string line;
    std::size_t sum = 0;
    std::unordered_set<std::pair<size_t, size_t>, pair_hash> tree_set;
    std::set<std::set<std::pair<size_t, size_t>>> set_of_squares;
    size_t j=0;
    while (cin >> line) {
        for (size_t i = 0; i<line.size(); i++) {
            if (line[i] == '#')
            {
                tree_set.insert({i,j});
            }

        }
        j++;
    }
    size_t square_size = line.size();

    for (const auto& [x,y] : tree_set) {
        count_rotated_square_found(x, y, square_size, tree_set, set_of_squares);
    }

    return std::to_string(set_of_squares.size());
}

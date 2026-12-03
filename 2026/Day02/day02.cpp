
std::map<char, size_t> residuals = {
    {'r', 0},
    {'o', 1},
    {'y', 2},
    {'g', 3},
    {'b', 4},
    {'v', 5},
};

AOC_DAY(Day02_1) {
    std::string line;
    std::size_t sum = 0;
    char current = 'r';

    cin >> line;
    for (auto& c : line) {
        int travel = residuals[c]-residuals[current];
        if (travel <= 0) travel += residuals.size();

        sum+=travel;
        current = c;
    }

    return std::to_string(sum);
}


AOC_DAY(Day02_2){
    std::string line;
    std::size_t sum = 0;
    std::string original_order = "roygbv";
    char current = 'r';
    cin >> line;

    char start = line[0];

    while (line.size() > 0) {
        for (int i=0; i>-6; i--) {
            int i_next_optimal = residuals[current]+i;
            if (i_next_optimal < 0) i_next_optimal += residuals.size();

            auto waypoint_found = line.find(original_order[i_next_optimal]);
            if (waypoint_found != string::npos) {
                int travel = residuals[original_order[i_next_optimal]]-residuals[current];
                if (travel <= 0) travel += residuals.size();
                sum += travel;
                current = original_order[i_next_optimal];
                line.erase(waypoint_found, 1);
                break;
            }
        }
    }

    return std::to_string(sum);
}
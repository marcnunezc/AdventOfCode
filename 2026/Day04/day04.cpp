AOC_DAY(Day04_1) {
    std::string line;
    std::size_t sum = 0;

    while (cin >> line) {

        std::string target = line;

        for (int i=0; i<target.size(); i++) {
            size_t candidate_size = i+1;
            bool is_valid = true;
            std::string candidate = target;

            for (auto j = 0; j<target.size(); j++) {

                if (target[j] == '?')
                continue;

                size_t candidate_j = j % candidate_size;

                if (target[j] != candidate[candidate_j]) {
                    if (candidate[candidate_j] == '?') {
                        candidate[candidate_j] = target[j];
                        continue;
                    }

                    is_valid = false;
                    break;
                }
            }
            if (is_valid) {
                sum+=candidate_size;
                break;
            }
        }
    }

    return std::to_string(sum);
}

AOC_DAY(Day04_2) {
    std::string line;
    std::size_t sum = 0;
    std::string target = "";

    while (cin >> line) {
        target += line;
    }

    for (int i=0; i<target.size(); i++) {
        size_t candidate_size = i+1;
        bool is_valid = true;
        std::string candidate = target;

        for (auto j = 0; j<target.size(); j++) {

            if (target[j] == '?')
            continue;

            size_t candidate_j = j % candidate_size;

            if (target[j] != candidate[candidate_j]) {
                if (candidate[candidate_j] == '?') {
                    candidate[candidate_j] = target[j];
                    continue;
                }

                is_valid = false;
                break;
            }
        }
        if (is_valid) {
            sum+=candidate_size;
            break;
        }
    }
    return std::to_string(sum);
}
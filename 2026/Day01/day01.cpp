AOC_DAY(Day01_1) {
    std::string line;
    std::size_t product = 1;
    std::map<std::size_t, std::size_t> id_map = {};
    std::vector<std::pair<std::size_t, std::size_t>> inverse_id_map;

    while (cin >> line)
    {
        size_t id = stoul(line);
        id_map[id]++;
    }

    inverse_id_map.reserve(id_map.size());
    for (auto pair : id_map) {
        inverse_id_map.push_back({pair.second, pair.first});
    }
    std::sort(inverse_id_map.begin(), inverse_id_map.end(), std::greater());

    for (size_t i=0; i<3; i++) {
        product *= inverse_id_map[i].second;
    }
    return std::to_string(product);
}

AOC_DAY(Day01_2){
    std::string line;
    std::size_t product = 1;
    std::map<std::size_t, std::size_t> id_map = {};
    std::vector<std::pair<std::size_t, std::size_t>> inverse_id_map;

    while (cin >> line)
    {
        size_t id = stoul(line);
        id_map[id]++;
    }

    inverse_id_map.reserve(id_map.size());
    for (auto pair : id_map) {
        inverse_id_map.push_back({pair.second, pair.first});
    }
    std::sort(inverse_id_map.begin(), inverse_id_map.end());

    for (size_t i=0; i<3; i++) {
        product *= inverse_id_map[i].second;
    }
    return std::to_string(product);
}
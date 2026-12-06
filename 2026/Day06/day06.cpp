AOC_DAY(Day06_1) {
    std::string line;
    std::size_t sum = 0;
    std::unordered_map<size_t, std::unordered_set<size_t>> connection_map;

    while (cin >> line) {

        size_t first = std::stoi(line.substr(0, line.find('-')));
        std::string list = line.substr(line.find('-')+1);
        std::vector<size_t> connection_list;
        auto pos = list.find(',');
        connection_list.push_back(std::stoi(list.substr(0, pos)));
        while (pos != string::npos) {
            list = list.substr(pos+1);
            pos = list.find(',');
            connection_list.push_back(std::stoi(list.substr(0, pos)));
        }

        for (auto conn : connection_list) {
            connection_map[first].insert(conn);
            connection_map[conn].insert(first);
        }
    }


    std::unordered_set<size_t> edge_lights,prev_edges = {};
    while (edge_lights.size() != 1) {
        prev_edges.insert(edge_lights.begin(), edge_lights.end());
        edge_lights.clear();
        for (const auto& [id, neigh_ids] : connection_map) {
            if (prev_edges.find(id) != prev_edges.end())
                continue;
            size_t valid_neighs = 0;
            for (auto& neigh : neigh_ids) {
                if (prev_edges.find(neigh) == prev_edges.end())
                    valid_neighs++;
            }
            if (valid_neighs<4) {
               edge_lights.insert(id);
            }
        }

    }

    return std::to_string(*edge_lights.begin());
}


AOC_DAY(Day06_2) {
    std::string line;
    std::size_t sum = 0;
    std::pair<int,int> target_coord_1 = {47,30};
    std::pair<int,int> target_coord_2 = {29,59};
    std::pair<int,int> target_coord_3 = {56,35};
    std::unordered_map<size_t, std::pair<int,int>> coordinate_map;

    std::unordered_map<size_t, std::unordered_set<size_t>> connection_map;

    while (cin >> line) {

        size_t first = std::stoi(line.substr(0, line.find('-')));
        std::string list = line.substr(line.find('-')+1);
        std::vector<size_t> connection_list;
        auto pos = list.find(',');
        connection_list.push_back(std::stoi(list.substr(0, pos)));
        while (pos != string::npos) {
            list = list.substr(pos+1);
            pos = list.find(',');
            connection_list.push_back(std::stoi(list.substr(0, pos)));
        }

        for (auto conn : connection_list) {
            connection_map[first].insert(conn);
            connection_map[conn].insert(first);
        }
    }

    // find first corner and find whole edge, assuming its laying on y-axis
    size_t first_corner;
    for (const auto& [id, neigh_ids] : connection_map) {
        if (neigh_ids.size()==2) {
            first_corner=id;
            break;
        }
    }
    size_t x=0;
    coordinate_map[first_corner] = {x,0};
    size_t next_light = *connection_map[first_corner].begin();
    coordinate_map[next_light] = {++x,0};
    while (connection_map[next_light].size() != 2) {
        auto& neigh_ids = connection_map[next_light];
        for (auto& neigh : neigh_ids) {
            if (connection_map[neigh].size()<4 && coordinate_map.find(neigh) == coordinate_map.end()) {
                coordinate_map[neigh] = {++x,0};
                next_light = neigh;
                break;
            }
        }
    }

    // find sequentially all y-level lights and compute its coordinates
    size_t y = 1;
    while (connection_map.size() != coordinate_map.size()) {
        auto prev_coordinate_map = coordinate_map;
        for (const auto& [id, neigh_ids] : connection_map) {
            if (coordinate_map.find(id) != coordinate_map.end())
                continue;
            size_t neighs_already_in_coordinate_map = 0;
            for (auto& neigh : neigh_ids) {
                if (prev_coordinate_map.find(neigh) != prev_coordinate_map.end()) {
                    neighs_already_in_coordinate_map++;
                    x = coordinate_map[neigh].first;
                }
                if (neighs_already_in_coordinate_map == 1) {
                    coordinate_map[id] = {x,y};
                }
            }
        }
        y++;
    }

    // check if rotation and translation is required
    auto target_vector_1_2 = std::pair{target_coord_2.first-target_coord_1.first, target_coord_2.second-target_coord_1.second};
    auto current_vector_1_2 =  std::pair{coordinate_map[2].first-coordinate_map[1].first, coordinate_map[2].second-coordinate_map[1].second};
    bool do_swap = target_vector_1_2 != current_vector_1_2;
    if (do_swap) {
        for (auto& [id, coord] : coordinate_map) {
            std::swap(coord.first, coord.second);
        }
    }

    auto translation_vector = std::pair{target_coord_1.first-coordinate_map[1].first, target_coord_1.second-coordinate_map[1].second};
    if (translation_vector.first || translation_vector.second) {
        for (auto& [id, coord] : coordinate_map) {
            coord.first += translation_vector.first;
            coord.second += translation_vector.second;
        }
    }

    std::string coord_2026 = std::to_string(coordinate_map[2026].first)+","+std::to_string(coordinate_map[2026].second);

    return coord_2026;
}
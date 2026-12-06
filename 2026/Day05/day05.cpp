enum BUTTONS {
    DISPLAY,
    MULTIPLY,
    DIVIDE,
    REPLACE,
    OCTAL,
    BKSP,
};


void apply_action(size_t& current_display, std::pair<BUTTONS,std::vector<size_t>> action) {

    BUTTONS button_action = action.first;
    switch (button_action) {
        case DISPLAY:
        {
            size_t digit = action.second[0];
            current_display = current_display*10+digit;
            break;
        }
        case MULTIPLY:
        {
            size_t digit = action.second[0];
            current_display = current_display*digit;
            break;
        }
        case DIVIDE:
        {
            size_t digit = action.second[0];
            current_display = current_display/digit;
            break;
        }
        case REPLACE: {

            std::string display_string = std::to_string(current_display);
            char source =  '0' + action.second[0];
            char replace =  '0' + action.second[1];
            std::replace(display_string.begin(), display_string.end(), source, replace);
            current_display = std::stoi(display_string);
            break;
        }
        case OCTAL:
            current_display = std::stoull(std::format("{:o}", current_display));
            break;
        case BKSP:
            current_display /= 10;
            break;
    }

}
void explore(size_t current_display,  std::pair<BUTTONS,std::vector<size_t>> action, size_t depth, std::set<size_t>& list_of_results, std::vector<std::pair<BUTTONS, std::vector<size_t>>>& list_of_actions) {

    apply_action(current_display, action);
    list_of_results.emplace(current_display);

    depth++;
    if (depth > 2)
        return;

    for (auto& action : list_of_actions) {
        explore(current_display, action, depth, list_of_results, list_of_actions);
    }

}


AOC_DAY(Day05_1) {
    std::string line;
    std::size_t sum = 0;
    std::vector<std::pair<BUTTONS, std::vector<size_t>>> list_of_actions;

    while (cin >> line) {
        if (line.find('*') != std::string::npos)
        {
            size_t digit = std::stoi(line.substr(line.find('*')+1));
            list_of_actions.push_back({MULTIPLY, {digit}});
        }
        else if (line.find('/') != std::string::npos)
        {
            size_t digit = std::stoi(line.substr(line.find('/')+1));
            list_of_actions.push_back({DIVIDE, {digit}});
        }
        else if (line.find('>') != std::string::npos)
        {
            size_t source = std::stoi(line.substr(line.find('-')-1));
            size_t replace = std::stoi(line.substr(line.find('>')+1));
            list_of_actions.push_back({REPLACE, {source, replace}});
        }
        else if (line.find('o') != std::string::npos)
        {
            list_of_actions.push_back({OCTAL, {}});
        }
        else if (line.find('b') != std::string::npos)
        {
            list_of_actions.push_back({BKSP, {}});
        }
        else {
            size_t digit = std::stoi(line.substr(line.find('[')+1));
            list_of_actions.push_back({DISPLAY, {digit}});
        }
    }

    std::size_t current_display = 0;
    std::set<size_t> list_of_results;
    list_of_results.emplace(current_display);
    for (auto& action : list_of_actions) {
        size_t depth = 0;
        explore(current_display, action, depth, list_of_results, list_of_actions);
    }

    for (auto& value : list_of_results) {
        sum += value;
    }

    return std::to_string(sum);
}

void explore_part_two(size_t current_display,  std::pair<BUTTONS,std::vector<size_t>> action, size_t depth, std::set<size_t>& list_of_results, std::vector<std::pair<BUTTONS, std::vector<size_t>>>& list_of_actions) {

    size_t initial_display = current_display;
    apply_action(current_display, action);

    if (current_display>9999) {
        current_display = initial_display;
    }

    if (!list_of_results.emplace(current_display).second)
        return;

    for (auto& action : list_of_actions) {
        explore_part_two(current_display, action, depth, list_of_results, list_of_actions);
    }

}


AOC_DAY(Day05_2) {
    std::string line;
    std::size_t sum = 0;
    std::vector<std::pair<BUTTONS, std::vector<size_t>>> list_of_actions;

    while (cin >> line) {
        if (line.find('*') != std::string::npos)
        {
            size_t digit = std::stoi(line.substr(line.find('*')+1));
            list_of_actions.push_back({MULTIPLY, {digit}});
        }
        else if (line.find('/') != std::string::npos)
        {
            size_t digit = std::stoi(line.substr(line.find('/')+1));
            list_of_actions.push_back({DIVIDE, {digit}});
        }
        else if (line.find('>') != std::string::npos)
        {
            size_t source = std::stoi(line.substr(line.find('-')-1));
            size_t replace = std::stoi(line.substr(line.find('>')+1));
            list_of_actions.push_back({REPLACE, {source, replace}});
        }
        else if (line.find('o') != std::string::npos)
        {
            list_of_actions.push_back({OCTAL, {}});
        }
        else if (line.find('b') != std::string::npos)
        {
            list_of_actions.push_back({BKSP, {}});
        }
        else {
            size_t digit = std::stoi(line.substr(line.find('[')+1));
            list_of_actions.push_back({DISPLAY, {digit}});
        }
    }


    std::size_t current_display = 0;
    std::set<size_t> list_of_results;
    list_of_results.emplace(current_display);
    for (auto& action : list_of_actions) {
        size_t depth = 0;
        explore_part_two(current_display, action, depth, list_of_results, list_of_actions);
    }

    for (auto& value : list_of_results) {
        sum += value;
    }

    return std::to_string(sum);
}
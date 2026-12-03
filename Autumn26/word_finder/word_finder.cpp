#include <vector>
#include <iostream>
#include <string>
#include <cstddef>

std::string get_col(
    int col_num,
    const std::vector<std::string>& grid) {

    std::string out;

    for (int i = 0; i < grid.size(); i++) {
        out.push_back(grid[i][col_num]);
    }

    return out;
}

std::string row_detect(
    const std::string& row,
    std::vector<std::string>& not_found) {

    std::string out(row.size(), '#');

    int j = 0;

    // For each word that has not been found
    while (j < not_found.size()) {

        const std::string& word = not_found[j];
        bool found = false;

        if (!word.empty() && word.size() <= row.size()) {

            // Test each possible starting position
            for (int start = 0;
                 start <= row.size() - word.size() && !found;
                 start++) {

                int count = 0;

                // Count consecutive matching characters
                while (count < word.size() &&
                       row[start + count] == word[count]) {
                    count++;
                }

                // If the entire word has been found
                if (count == word.size()) {

                    for (int i = 0; i < word.size(); i++) {
                        out[start + i] = word[i];
                    }

                    found = true;
                }
            }
        }

        // Remove the word if it has been found
        if (found) {
            not_found.erase(not_found.begin() + j);
        }
        else {
            j++;
        }
    }

    return out;
}

std::string col_detect(
    const std::string& col,
    std::vector<std::string>& not_found) {

    return row_detect(col, not_found);
}

void merge_solution(
    const std::vector<std::string>& solved_rows,
    const std::vector<std::string>& solved_cols,
    std::vector<std::string>& solution) {

    solution.clear();

    // Copy the solved rows into the solution
    for (int i = 0; i < solved_rows.size(); i++) {
        solution.push_back(solved_rows[i]);
    }

    // Merge the solved columns into the solution
    for (int i = 0; i < solved_cols.size(); i++) {
        for (int j = 0; j < solution.size(); j++) {

            if (solution[j][i] == '#') {
                solution[j][i] = solved_cols[i][j];
            }
        }
    }
}

void find_words(
    const std::vector<std::string>& grid,
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found) {

    not_found = words;
    solution.clear();

    if (grid.empty()) {
        return;
    }

    std::vector<std::string> solved_rows;

    // Search each row in the grid
    for (int i = 0; i < grid.size(); i++) {
        solved_rows.push_back(row_detect(grid[i], not_found));
    }

    std::vector<std::string> solved_cols;

    // Search each column in the grid
    for (int i = 0; i < grid[0].size(); i++) {

        std::string col = get_col(i, grid);

        solved_cols.push_back(col_detect(col, not_found));
    }

    // Combine the horizontal and vertical solutions
    merge_solution(solved_rows, solved_cols, solution);
}

int main() {

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {
        "peanut",
        "bot",
        "mango",
        "apple",
        "cinnamon"
    };

    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found);

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {
        "mango",
        "cinnamon"
    };

    if ((solution == expected_solution) &&
        (not_found == expected_not_found)) {

        std::cout << "test passed" << std::endl;
    }
    else {
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;

    for (int i = 0; i < solution.size(); i++) {
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;

    for (int i = 0; i < not_found.size(); i++) {
        std::cout << not_found[i] << std::endl;
    }

    return 0;
}
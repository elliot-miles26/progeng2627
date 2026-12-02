#include <vector>
#include <iostream>
#include <string>

std::string get_col(int col_num, const std::vector<std::string>& grid) {
    std::string out;

    for (int i = 0; i < grid.size(); i++) {
        out.push_back(grid[i][col_num]);
    }

    return out;
}

std::string row_detect(
    const std::vector<std::string>& words,
    const std::string row, 
    std::vector<std::string>& not_found) {

    std::string out(row.size(), '#');

    // the current index through the word that's being checked
    int count = 0;

    // the index of the first letter of the word being tested
    int first_idx = 0;

    // temporary string to store the current progress of the word
    std::string temp;

    // for word in list of words not found yet
    for (int j = 0; j < not_found.size(); j++) {

        count = 0;
        temp.clear();

        if (not_found[j].empty()) {
            continue;
        }

        // for letter in row
        for (int k = 0; k < row.size(); k++) {

            // if the letter matches the letter in the word being tested at count idx
            if (row[k] == not_found[j][count]) {

                if (count == 0) {
                    first_idx = k;
                }

                temp.push_back(row[k]);
                count++;

                // if the whole word has been found
                if (count == not_found[j].size()) {

                    for (int i = 0; i < temp.size(); i++) {
                        out[first_idx + i] = temp[i];
                    }

                    not_found.erase(not_found.begin() + j);
                    j--;
                    break;
                }
            }

            else {
                k = k - count;
                temp.clear();
                count = 0;
            }
        }
    }

    return out;
}

std::string col_detect(
    const std::vector<std::string>& words,
    const std::string col, 
    std::vector<std::string>& not_found) {

    return row_detect(words, col, not_found);
}

void merge_solution(
    const std::vector<std::string>& solved_rows,
    const std::vector<std::string>& solved_cols,
    std::vector<std::string>& solution) {

    solution.clear();

    // for each row in solved_rows, put this as an entry in solution
    for (int i = 0; i < solved_rows.size(); i++) {
        solution.push_back(solved_rows[i]);
    }

    // for column in cols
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
    std::vector<std::string>& not_found
)

{
    not_found = words;
    solution.clear();

    if (grid.empty()) {
        return;
    }

    std::vector<std::string> solved_rows;

    // for row in grid
    for (int i = 0; i < grid.size(); i++) {
        std::string row = grid[i];

        solved_rows.push_back(row_detect(words, row, not_found));
    }

    std::vector<std::string> solved_cols;

    // for column in grid
    for (int i = 0; i < grid[0].size(); i++) {
        std::string col = get_col(i, grid);

        solved_cols.push_back(col_detect(words, col, not_found));
    }

    merge_solution(solved_rows, solved_cols, solution);

}

int main(){

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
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

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if ((solution == expected_solution) && (not_found == expected_not_found)){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }
}
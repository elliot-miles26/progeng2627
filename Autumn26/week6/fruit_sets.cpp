#include <fstream>
#include <vector>
#include <string>

int search_vector(std::string s, const std::vector<std::string>& vin) {
    for (int i = 0; i < vin.size(); i++) {
        if (s == vin[i]) {
            return i;
        }
    }
    return -1;
}

void union_vector(
    const std::vector<std::string>& vin1, 
    const std::vector<std::string>& vin2, 
    std::vector<std::string>& vout) {

    for (int i = 0; i < vin1.size(); i++) {
        // for every word in v1, check if it's in v2. If it is, don't add it. If it isn't, add it. Then add every in v2
        if (search_vector(vin1[i], vin2) < 0) {
            vout.push_back(vin1[i]);
        }
    }

    for (int i = 0; i < vin2.size(); i++) {
        vout.push_back(vin2[i]);
    }
}

void intersection_vector(
    const std::vector<std::string>& vin1, 
    const std::vector<std::string>& vin2, 
    std::vector<std::string>& vout) {

    for (int i = 0; i < vin1.size(); i++) {
        if (search_vector(vin1[i], vin2) >= 0) {
            vout.push_back(vin1[i]);
        }
    } 
}

int main() {
    std::ifstream infile1;
    std::ifstream infile2;

    std::vector<std::string> v1;
    std::vector<std::string> v2;

    infile1.open("warehouse1.txt");
    infile2.open("warehouse2.txt");

    std::string tmp;

    while (infile1 >> tmp) {
        v1.push_back(tmp);
    }

    while (infile2 >> tmp) {
        v2.push_back(tmp);
    }

    infile1.close();
    infile2.close();


    std::vector<std::string> union_v;
    std::vector<std::string> int_v;

    union_vector(v1, v2, union_v);
    intersection_vector(v1, v2, int_v);

    std::ofstream union_outfile;
    std::ofstream int_outfile;

    union_outfile.open("union.txt");
    int_outfile.open("intersection.txt");

    for (int i = 0; i < union_v.size(); i++) {
        union_outfile << union_v[i] << std::endl;
    }

    for (int i = 0; i < int_v.size(); i++) {
        int_outfile << int_v[i] << std::endl;
    }

    union_outfile.close();
    int_outfile.close();
}
#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <utility>
#include <algorithm>

std::vector<int> mostCommon(const std::vector<int>& ids);

int main() {
  std::ifstream file("input");
  std::vector<int> input; 
  int x;

  while(file >> x) {
    input.push_back(x);
  }

  std::vector<int> ids = mostCommon(input); 

  std::cout << ids[0] << '\n' << ids[1] << '\n' << ids[2] << '\n';
  std::cout << ids[0] * ids[1] * ids[2]; 
}

std::vector<int> mostCommon(const std::vector<int>& ids) { 
  std::unordered_map<int, int> counts; 
  //std::vector<int> counts(1000, 0);
  
  for(int id : ids) {
    counts[id]++;
  }

  //associate each count with the correct ID
  //std::vector<std::pair<int, int>> idCount; 
  /*
  for (int i = 0; i < counts.size(); i++) {
    if (counts[i] > 0) {
      idCount.push_back({i, counts[i]});
    }
  }
    */

  //sort IDs by count, highest first
  std::vector<std::pair<int, int>> idCount(counts.begin(), counts.end());
  std::sort(idCount.begin(), idCount.end(), [](const auto& a, const auto& b) {
    // part 2: return a.second < b.second
    return a.second > b.second;
  });

  std::vector<int> result;
  for(int i = 0; i < 3; i++) {
    result.push_back(idCount[i].first);
  }

  return result;

  
}









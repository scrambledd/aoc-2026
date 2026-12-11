#include <iostream>
#include <fstream>

const std::string colorPattern = "roygbv";

int dist(int current, int target);
int solution1(const std::string& program);
int solution2(const std::string& program);

int main() {
std::ifstream file("input2");
std::string program;
file >> program;

std::cout << solution1(program) << "\n";
std::cout << solution2(program);

}

int dist(int current, int target) {
  // add 6 to handle negative numbers
  // use mod to handle wrapping and avoid building the string
  int d = (target - current + 6) % 6;
  
  return d == 0 ? 6 : d; 
}

int solution1(const std::string& program) {
  int result = 0;
  int current = 0;
  
  for (char c : program) {
    int target = colorPattern.find(c);

    int d = dist(current, target);

    result += d;
    current = target;
}

return result;
//std::vector<char> colors = {'r', 'o', 'y', 'g', 'b', 'v'};
//std::unordered_map<char, int> colors;

//for (size_t i = 0; i < waypointPattern.size(); i++) {
//colors[waypointPattern[i]] = i;}

}

int solution2(const std::string& program) {

  int counts[6] = {0};
  for (char c : program) {
    counts[colorPattern.find(c)]++; 
  }

  int result = 0;
  int current = 0;
  
  for (size_t i = 0; i < program.size(); i++) {
    int bestColor = -1;
    int bestDist = 0;
    
    //check which color that takes us the farthest from remaining colors
    for (int target = 0; target < 6; target++) {
      if (counts[target] == 0) continue;
      int d = dist(current, target);
      
      if (d > bestDist) {
      bestDist = d;
      bestColor = target;
    }
  }

  result+=bestDist;
  counts[bestColor]--;
  current = bestColor;

}

return result;
  
}
















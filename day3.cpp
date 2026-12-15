#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <fstream>

const char tree = '#';

int solution1(const std::vector<std::string> &grid);
int solution2(const std::vector<std::string> &grid);

int main() {
  std::ifstream file("input3");

  std::vector<std::string> grid;
  std::string row;

  while (file >> row) {
    grid.push_back(row);
  }

  int result1 = solution1(grid);
  int result2 = solution2(grid);
  
  std::cout << result1 << "\n";
  std::cout << result2 << "\n";
 
}

int solution1(const std::vector<std::string> &grid) {

  const int rows = static_cast<int>(grid.size());
  const int cols = static_cast<int>(grid[0].size());

  int count = 0;

  for (int row = 0; row < rows; ++row) {
    for (int col = 0; col < cols; ++col) {
      if (grid[row][col] != tree) continue;

      const int maxD = std::min(rows - row, cols - col) - 1;

      for (int d = 1; d <= maxD; ++d) {
        if (grid[row][col + d] == tree &&
            grid[row + d][col] == tree &&
            grid[row + d][col + d] == tree) {
          ++count;
        }
      }
    }
  }

  return count;
}

int solution2(const std::vector<std::string> &grid) {
  const int rows = static_cast<int>(grid.size());
  const int cols = static_cast<int>(grid[0].size());

  auto isTree = [&](int row, int col) {
    return row >= 0 && row < rows && col >= 0 && col < cols && grid[row][col] == tree;
  };

  int count = 0;

  // corner 1
  for (int row1 = 0; row1 < rows; ++row1) {
    for (int col1 = 0; col1 < cols; ++col1) {
      if (!isTree(row1, col1)) continue;

      // corner 2
      //check for trees that aren't above (row2 >= row1) and to the right (col2 > col1), so it's counted once
      for (int row2 = row1; row2 < rows; ++row2) {
        for (int col2 = col1 + 1; col2 < cols; ++col2) {
          if (!isTree(row2, col2)) continue;

          // corner 1 -> corner 2
          const int dRow = row2 - row1;
          const int dCol = col2 - col1;

          // rotate edge (dRow, dCol) by 90 degrees: (dCol, -dRow)
          // corner 2 -> corner 3
          const int row3 = row2 + dCol;
          const int col3 = col2 - dRow;

          if (!isTree(row3, col3)) continue;

          // corner 1 -> corner 4
          const int row4 = row1 + dCol;
          const int col4 = col1 - dRow;

          if (!isTree(row4, col4)) continue;

          // all 4 corners are trees
          ++count;
        }
      }
    }
  }
  return count;
}

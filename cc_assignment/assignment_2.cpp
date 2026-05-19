#include <bits/stdc++.h>
using namespace std;

struct Cell {
    int parent_i, parent_j;
    double f, g, h;
};

bool isValid(int row, int col, int ROW, int COL) {
    return (row >= 0 && row < ROW && col >= 0 && col < COL);
}

bool isUnBlocked(vector<vector<int>> &grid, int row, int col) {
    return grid[row][col] == 1;
}

bool isDestination(int row, int col, pair<int, int> dest) {
    return (row == dest.first && col == dest.second);
}

double calculateHValue(int row, int col, pair<int, int> dest) {
    return sqrt((row - dest.first) * (row - dest.first) +
                (col - dest.second) * (col - dest.second));
}

void tracePath(vector<vector<Cell>> &cellDetails, pair<int, int> dest) {
    int row = dest.first;
    int col = dest.second;

    stack<pair<int, int>> path;

    while (!(cellDetails[row][col].parent_i == row &&
             cellDetails[row][col].parent_j == col)) {
        path.push({row, col});
        int temp_row = cellDetails[row][col].parent_i;
        int temp_col = cellDetails[row][col].parent_j;
        row = temp_row;
        col = temp_col;
    }

    path.push({row, col});

    cout << "\nShortest Path:\n";
    while (!path.empty()) {
        auto p = path.top();
        path.pop();
        cout << "(" << p.first << ", " << p.second << ") ";
    }
    cout << endl;
}

// A* Search Algorithm
void aStarSearch(vector<vector<int>> &grid,
                 pair<int, int> src,
                 pair<int, int> dest,
                 int ROW, int COL) {

    if (!isValid(src.first, src.second, ROW, COL)) {
        cout << "Invalid Source\n";
        return;
    }

    if (!isValid(dest.first, dest.second, ROW, COL)) {
        cout << "Invalid Destination\n";
        return;
    }

    if (!isUnBlocked(grid, src.first, src.second) ||
        !isUnBlocked(grid, dest.first, dest.second)) {
        cout << "Source or Destination is blocked\n";
        return;
    }

    if (isDestination(src.first, src.second, dest)) {
        cout << "Already at Destination\n";
        return;
    }

    vector<vector<bool>> closedList(ROW, vector<bool>(COL, false));
    vector<vector<Cell>> cellDetails(ROW, vector<Cell>(COL));

    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            cellDetails[i][j].f = DBL_MAX;
            cellDetails[i][j].g = DBL_MAX;
            cellDetails[i][j].h = DBL_MAX;
            cellDetails[i][j].parent_i = -1;
            cellDetails[i][j].parent_j = -1;
        }
    }

    int i = src.first;
    int j = src.second;

    cellDetails[i][j].f = 0.0;
    cellDetails[i][j].g = 0.0;
    cellDetails[i][j].h = 0.0;
    cellDetails[i][j].parent_i = i;
    cellDetails[i][j].parent_j = j;

    set<pair<double, pair<int, int>>> openList;
    openList.insert({0.0, {i, j}});

    // Directions: N, S, E, W, NE, NW, SE, SW
    int dx[] = {-1, 1, 0, 0, -1, -1, 1, 1};
    int dy[] = {0, 0, 1, -1, 1, -1, 1, -1};
    double cost[] = {1, 1, 1, 1, 1.414, 1.414, 1.414, 1.414};

    while (!openList.empty()) {
        auto p = *openList.begin();
        openList.erase(openList.begin());

        i = p.second.first;
        j = p.second.second;
        closedList[i][j] = true;

        for (int dir = 0; dir < 8; dir++) {
            int new_i = i + dx[dir];
            int new_j = j + dy[dir];

            if (isValid(new_i, new_j, ROW, COL)) {

                if (isDestination(new_i, new_j, dest)) {
                    cellDetails[new_i][new_j].parent_i = i;
                    cellDetails[new_i][new_j].parent_j = j;
                    cout << "\nDestination Found!";
                    tracePath(cellDetails, dest);
                    return;
                }

                if (!closedList[new_i][new_j] &&
                    isUnBlocked(grid, new_i, new_j)) {

                    double gNew = cellDetails[i][j].g + cost[dir];
                    double hNew = calculateHValue(new_i, new_j, dest);
                    double fNew = gNew + hNew;

                    if (cellDetails[new_i][new_j].f == DBL_MAX ||
                        cellDetails[new_i][new_j].f > fNew) {

                        openList.insert({fNew, {new_i, new_j}});

                        cellDetails[new_i][new_j].f = fNew;
                        cellDetails[new_i][new_j].g = gNew;
                        cellDetails[new_i][new_j].h = hNew;
                        cellDetails[new_i][new_j].parent_i = i;
                        cellDetails[new_i][new_j].parent_j = j;
                    }
                }
            }
        }
    }

    cout << "No Path Found\n";
}

// ---------------- MAIN FUNCTION ----------------
int main() {
    int ROW, COL;
    cout << "Enter number of rows and columns: ";
    cin >> ROW >> COL;

    vector<vector<int>> grid(ROW, vector<int>(COL));
    cout << "Enter grid (1 = walkable, 0 = blocked):\n";
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            cin >> grid[i][j];
        }
    }

    pair<int, int> src, dest;
    cout << "Enter source (row col): ";
    cin >> src.first >> src.second;

    cout << "Enter destination (row col): ";
    cin >> dest.first >> dest.second;

    aStarSearch(grid, src, dest, ROW, COL);
    return 0;
}

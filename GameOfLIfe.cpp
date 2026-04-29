#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <unistd.h>

using namespace std;

struct Cell
{
    int state;
    int neighbours;
};

void Show(vector<vector<Cell>> matrix)
{
    for (int i = 0; i < matrix.size(); i++)
    {
        for (int j = 0; j < matrix[0].size(); j++)
        {
            cout << matrix[i][j].state << " ";
        }
        cout << endl;
    }
    usleep(150000);
    system("clear");
}

void ResetNeibours(vector<vector<Cell>> matrix)
{
    for (int i = 0; i < matrix.size(); i++){
        for (int j = 0; j < matrix[0].size(); j++)
        {
            matrix[i][j].neighbours = 0;
        }
    }
}

int main()
{
    cout << "Number of rounds: ";
    int rounds = []()
    {
        string temp;
        cin >> temp;
        return stoi(temp);
    }();

    ifstream txt("matrix.txt");
    string line;

    vector<vector<Cell>> matrix;

    while (getline(txt, line))
    {
        vector<Cell> row;

        for (size_t i = 0; i < line.size(); i++)
        {
            Cell c;
            c.state = line[i] - '0';
            c.neighbours = 0;

            row.push_back(c);
        }

        matrix.push_back(row);
    }

    uint width = matrix[0].size();
    uint height = matrix.size();

    for (size_t r = 0; r < rounds; r++)
    {
        for (int i = 0; i < height; i++)
        {
            for (int j = 0; j < width; j++)
            {
                matrix[i][j].neighbours = 0;

                //top
                if (i - 1 >= 0) 
                {
                    if (j - 1 >= 0 && matrix[i - 1][j - 1].state == 1)
                        matrix[i][j].neighbours++;
                    if (matrix[i - 1][j].state == 1)
                        matrix[i][j].neighbours++;
                    if (j + 1 < width && matrix[i - 1][j + 1].state == 1)
                        matrix[i][j].neighbours++;
                }

                //middle
                if (j - 1 >= 0 && matrix[i][j - 1].state == 1)
                    matrix[i][j].neighbours++;
                if (j + 1 < width && matrix[i][j + 1].state == 1)
                    matrix[i][j].neighbours++;
                
                //bottom
                if (i + 1 < height)
                {
                    if (j - 1 >= 0 && matrix[i + 1][j - 1].state == 1)
                        matrix[i][j].neighbours++;
                    if (matrix[i + 1][j].state == 1)
                        matrix[i][j].neighbours++;
                    if (j + 1 < width && matrix[i + 1][j + 1].state == 1)
                        matrix[i][j].neighbours++;
                }
            }
        }

        //change
        for (size_t i = 0; i < height; i++)
        {
            for (size_t j = 0; j < width; j++)
            {
                if (matrix[i][j].state == 1)
                {
                    if (matrix[i][j].neighbours < 2)
                        matrix[i][j].state = 0;
                    if (matrix[i][j].neighbours == 2 || matrix[i][j].neighbours == 3)
                        continue; // just for clarity
                    if (matrix[i][j].neighbours > 3)
                        matrix[i][j].state = 0;
                }
                else
                {
                    if (matrix[i][j].neighbours == 3)
                        matrix[i][j].state = 1;
                }
            }
        }
        
        ResetNeibours(matrix);
        Show(matrix);
    }
}
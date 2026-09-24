class Solution {
public:

    bool isValidRow(vector<vector<char>>& board, int i)
    {
        unordered_set<char> s;
        for(int j=0; j<9; j++)
        {
            char c = board[i][j];
            if(c == '.')
            {
                continue;
            }
            if(s.find(c) != s.end())
            {
                return false;
            }
            s.insert(c);
        }

        return true;
    }

    bool isValidCol(vector<vector<char>>& board, int j)
    {
        unordered_set<char> s;
        for(int i=0; i<9; i++)
        {
            char c = board[i][j];
            if(c == '.')
            {
                continue;
            }
            if(s.find(c) != s.end())
            {
                return false;
            }
            s.insert(c);
        }

        return true;
    }

    bool isValidSubMatrix(vector<vector<char>>& board, int i, int j)
    {
        unordered_set<char> s;
        for(int x=i; x < i+3; x++)
        {
            for(int y=j; y < j+3; y++)
            {
                char c = board[x][y];

                if(c=='.') // can be any character, so ignore
                {
                    continue;
                }

                if(s.find(c) != s.end())
                {
                    return false;
                }
                s.insert(c);
            }
        }
        return true;
    }
    
    bool isValidSudoku(vector<vector<char>>& board) {
        /*
        Approach-
            check for valid rows
                - for given row, maintain a hash table (to simplify hash set)
                    - and if current element already exists, return false
                    - else, insert current element in set, and iterate to next element
            check for valid cols
            check for valid sub-grids
            early exit if any check fails
        */

        for(int row = 0; row < 9; row++)
        {
            if(isValidRow(board, row) == false)
            {
                //cout << "returning false from row "<< row << endl;
                return false; 
            }
        }

        for(int col=0; col<9; col++)
        {
            if(isValidCol(board, col) == false)
            {
                //cout << "returning false from col "<< col << endl;
                return false;
            }
        }

        for(int row=0; row < 9; row = row+3)
        {
            for(int col=0; col<9; col = col + 3)
            {
                if(isValidSubMatrix(board, row, col) == false)
                {
                    //cout << "returning false from row "<< row << " "<<col<<endl;
                    return false;
                }
            }
        }

        return true;
    }
};

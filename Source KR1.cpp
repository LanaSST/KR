#include <iostream>
#include <fstream>
#include <windows.h>
#include <cstdlib>

// Очистка консоли
void clear_console()
{
    #ifdef _WIN32
        std::system("cls");
    #else
        std::system("clear");
    #endif
}

//Выделение памяти для игрового поля
int** createPlayField(int& nRows, int& nCols)
{
    int** playField{nullptr};
    playField = new int*[nRows]();
    for(int i = 0; i < nRows; ++i)
    {
        playField[i] = new int[nCols]();
    }
    return playField;
}

//Освобождение памяти игрового поля
void deletePlayField(int** playField, int& nRows)
{
    for(int i = 0; i < nRows; ++i)
    {
       delete[] playField[i];
    }
    delete[] playField;
}

//Заполнение игрового поля из файла с входными данными
int** fillPlayField(int& nRows, int& nCols)
{
    int** playField{nullptr};
    std::ifstream ifile("in.txt");
	if (!ifile.is_open())
    {
		std::cout << "File \"in.txt\" is invalid!" << std::endl;
        return nullptr;
	}
    ifile >> nRows >> nCols;
    if(nRows <= 0 || nCols <= 0)
    {
        std::cout << "Rows or Cols is invalid!" << std::endl;
        return nullptr;
    }

    playField = createPlayField(nRows, nCols);

    int nX{};
    int nY{};

    while (ifile >> nX >> nY) {
        playField[nX][nY] = 1;
    }
	ifile.close();
    return playField;
}

//Сохранение предыдущего состояния игрового поля
void savePlayField(int** playFieldNew, int** playFieldOld, int nRows, int nCols)
{
    for(int i = 0; i < nRows; ++i)
    {
        for(int j = 0; j < nCols; ++j)
        {
            playFieldNew[i][j] = playFieldOld[i][j];
        }
    }   
}

//Вывод на экран игрового поля
void printPlayField(int** playField, int nRows, int nCols)
{
    //clear_console(); //у меня не работает
    static int nStep{};
    int nAliveCells{};
    for(int i = 0; i < nRows; ++i)
    {
        for(int j = 0; j < nCols; ++j)
        {
            if(playField[i][j] == 1)
                ++nAliveCells;
            std::cout << (playField[i][j] == 1 ? "*" : "-") << " ";
        }
        std::cout << std::endl;
    }
    std::cout << "Generation: " << ++nStep << ". Alive cells: " << nAliveCells << std::endl;
    
}

//Подсчет живых соседей для заданной ячейки
int calcNeighbor(int** playField, int nRows, int nCols, int iCell, int jCell)
{
    int nAliveCells{};
    for(int i = iCell - 1; i <= iCell + 1; ++i)
    {   
        if(i < 0 || i >= nRows)
            continue;         
        for(int j = jCell - 1; j <= jCell + 1; ++j)
        {       
            if(j < 0 || j >= nCols)
                continue;           
            if(i == iCell && j == jCell)
                continue;           
        
            if(playField[i][j] == 1)
            {            
                ++nAliveCells;                        
            }
        }   
    }
    return nAliveCells;
}

//Проверка, заполнено ли все поле мертвыми клетками для возможного выхода из игры и подсчет живых
bool checkPlayField(int** playField, int nRows, int nCols, int& nAliveCells)
{
    nAliveCells = 0;
    int nNotAliveCells{};
    int nCount = nRows * nCols;
    for(int i = 0; i < nRows; ++i)
    {
        for(int j = 0; j < nCols; ++j)
        {   
            if(playField[i][j] == 0)
                ++nNotAliveCells;
            else
                ++nAliveCells;
        }
    }
    if(nNotAliveCells == nCount)
        return true;
    return false;    
}

int main() 
{
    int** playField{nullptr};
    int** playFieldPrev{nullptr};
    int nRows{};
    int nCols{};
    int nAliveCells{};

    playField = fillPlayField(nRows, nCols);

    if(playField)
    {
        playFieldPrev = createPlayField(nRows, nCols);
        savePlayField(playFieldPrev, playField, nRows, nCols);
        printPlayField(playField, nRows, nCols);
        if(checkPlayField(playField, nRows, nCols, nAliveCells))
        {
            std::cout << "All cells are dead. Game over." << std::endl;
            deletePlayField(playField, nRows);
            deletePlayField(playFieldPrev, nRows);
            return 0;
        }

        bool lChange{false};
        int nAliveNei{};
        do
        {
            Sleep(1000);
            lChange = false;
            for(int i = 0; i < nRows; ++i)
            {
                for(int j = 0; j < nCols; ++j)
                {
                    nAliveNei = calcNeighbor(playFieldPrev, nRows, nCols, i, j);
                    if(playFieldPrev[i][j] == 0 && nAliveNei == 3) {
                        playField[i][j] = 1;
                        //std::cout << "Alive: [" << i << "," << j << "] n: " << nAliveNei << std::endl;
                        lChange = true;
                    }
                    else if(playFieldPrev[i][j] == 1 && (nAliveNei < 2 || nAliveNei > 3)) {
                        playField[i][j] = 0;
                        //std::cout << "Not Alive: [" << i << "," << j << "] n: " << nAliveNei << std::endl;
                        lChange = true;
                    }
                }
            }
            auto lGameOver = checkPlayField(playField, nRows, nCols, nAliveCells);
            printPlayField(playField, nRows, nCols);
            if(!lChange)
            {
                std::cout << "The world has stagnated. Game over." << std::endl;
                break;
            }
            if(lGameOver)
            {
                std::cout << "All cells are dead. Game over." << std::endl;
                break;
            }
            savePlayField(playFieldPrev, playField, nRows, nCols);
        }
        while(true);

        deletePlayField(playField, nRows);
        deletePlayField(playFieldPrev, nRows);
    }

    return 0;
}

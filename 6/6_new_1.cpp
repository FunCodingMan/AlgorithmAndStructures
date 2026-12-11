/*
Условие:
6. Распил бруса (9) (14.10)
На пилораму привезли брус длиной L метров. Требуется сделать N распилов. Распилы делят брус на части, длина которых выражается натуральными числами. Стоимость одного распила равна длине распиливаемого бруса. Определить минимальную стоимость распила. 
Ввод. В первой строке содержатся через пробел натуральные числа L (2 ≤ L ≤ 10^9) и N (N < L) – длина бруса и число распилов.
Вывод. В единственной строке вывести минимальную стоимость распилов.
Примеры
Ввод 1         Ввод 2
100 3          10 4 
Вывод 1        Вывод 2
105            18


Автор: Камалов Данил Маратович
Среда выполнения: Visual Studio Code, g++
*/

#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <algorithm>
#include <locale.h>

using namespace std;

const string DEFAULT_OUTPUT_FILE = "OUTPUT.TXT";

struct HeapNode {
    long long length;
    long long count;
};

struct Heap {
    vector<HeapNode> nodes;
};

void InitHeap(Heap& heap)
{
    heap.nodes.clear();
}

bool IsHeapEmpty(const Heap& heap)
{
    return heap.nodes.empty();
}

HeapNode PeekHeapMin(const Heap& heap)
{
    return heap.nodes[0];
}

void SwapHeapNodes(Heap& heap, int firstIdx, int secondIdx)
{
    swap(heap.nodes[firstIdx], heap.nodes[secondIdx]);
}

void SiftUp(Heap& heap, int idx)
{
    while (idx > 0)
    {
        int parentIdx = (idx - 1) / 2;

        if (heap.nodes[idx].length >= heap.nodes[parentIdx].length)
        {
            return;
        }

        SwapHeapNodes(heap, idx, parentIdx);
        idx = parentIdx;
    }
}

void SiftDown(Heap& heap, int idx)
{
    int size = heap.nodes.size();
    while (true)
    {
        int leftChild = idx * 2 + 1;
        int rightChild = idx * 2 + 2;
        int smallest = idx;

        if (leftChild < size && heap.nodes[leftChild].length < heap.nodes[smallest].length)
        {
            smallest = leftChild;
        }

        if (rightChild < size && heap.nodes[rightChild].length < heap.nodes[smallest].length)
        {
            smallest = rightChild;
        }

        if (smallest == idx)
        {
            return;
        }

        SwapHeapNodes(heap, smallest, idx);
        idx = smallest;
    }
}

void PushHeap(Heap& heap, const HeapNode& group)
{
    heap.nodes.push_back(group);
    SiftUp(heap, heap.nodes.size()- 1);
}

HeapNode PopHeapMin(Heap& heap)
{
    HeapNode minNode = heap.nodes[0];
    int lastIdx = heap.nodes.size() - 1;

    if (lastIdx > 0)
    {
        heap.nodes[0] = heap.nodes[lastIdx];
    }
    heap.nodes.pop_back();

    if (!IsHeapEmpty(heap))
    {
        SiftDown(heap, 0);
    }

    return minNode;
}

long long CalculateCostOfCuts(const long long lengthOfWood, const long long countOfCuts)
{
    if (countOfCuts == 0)
    {
        return 0;
    }

    Heap heap;
    InitHeap(heap);

    PushHeap(heap, {1, countOfCuts});
    PushHeap(heap, {lengthOfWood - countOfCuts, 1});

    long long totalCost = 0;

    while (!IsHeapEmpty(heap))
    {
        HeapNode smallestGroup = PopHeapMin(heap);

        while (!IsHeapEmpty(heap) && PeekHeapMin(heap).length == smallestGroup.length)
        {
            smallestGroup.count += PopHeapMin(heap).count;
        }

        if (IsHeapEmpty(heap) && smallestGroup.count == 1)
        {
            break;
        }

        if (smallestGroup.count >= 2)
        {
            long long pairsCount = smallestGroup.count / 2;
            long long mergedLength = smallestGroup.length * 2;

            totalCost += pairsCount * mergedLength;
            PushHeap(heap, {mergedLength, pairsCount});

            smallestGroup.count %= 2;
        }

        if (smallestGroup.count == 1)
        {
            HeapNode nextSmallestGroup = PopHeapMin(heap);
            long long combinedLength = smallestGroup.length + nextSmallestGroup.length;

            totalCost += combinedLength;
            PushHeap(heap, {combinedLength, 1});

            nextSmallestGroup.count--;
            if (nextSmallestGroup.count > 0)
            {
                PushHeap(heap, nextSmallestGroup);
            }
        }
    }

    return totalCost;
}

void PrintAndSaveResults(const long long res, const string& outputFileName)
{
    ofstream fout(outputFileName);
    
    cout << res << endl;

    if (fout.is_open())
    {
        fout << res << endl;
    }
}

void Loop()
{
    string filename;
    cout << "=== Распил бруса (Задача 6) ===" << endl;

    while (true)
    {
        cout << "\nВведите имя файла с данными (например, INPUT.TXT или 'exit' для выхода): ";
        cin >> filename;

        if (filename == "exit" || filename == "quit" || filename == "q")
        {
            cout << "Завершение работы программы." << endl;
            break;
        }

        ifstream fin(filename);
        if (!fin.is_open())
        {
            cout << "Ошибка: Не удалось открыть файл '" << filename << "'. Проверьте путь и повторите попытку." << endl;
            continue;
        }

        long long lengthOfWood;
        long long countOfCuts;
        if (!(fin >> lengthOfWood >> countOfCuts))
        {
            cout << "Ошибка: Неверный формат данных в файле." << endl;
            continue;
        }

        long long res = CalculateCostOfCuts(lengthOfWood, countOfCuts);

        cout << "\n--- Результат анализа (файл: " << filename << ") ---" << endl;
        PrintAndSaveResults(res, DEFAULT_OUTPUT_FILE);
        cout << "Результат также сохранен в файл " << DEFAULT_OUTPUT_FILE << endl;
        cout << "-----------------------------------------------" << endl;
    }
}

int main()
{
    setlocale(LC_ALL, "ru_RU.CP1251");
    Loop();
    return 0;
}
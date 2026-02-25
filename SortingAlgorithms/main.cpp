#include <iostream>
#include <vector>
#include <algorithm>


//==============================================
//Insertion Sort================================

void InsertionSort(std::vector<int>& vec)
{
    for (size_t i = 1; i < vec.size(); ++i)
    {
        int key = vec[i];
        int j = i - 1;

        while (j >= 0 && vec[j] > key)
        {
            vec[j + 1] = vec[j];
            --j;
        }

        vec[j + 1] = key;
    }
}

void InsertionSortExercise()
{
    std::cout << "Insertion Sort!\n";

    std::vector<int> vec(20);

    for (size_t i = 0; i < vec.size(); ++i)
    {
        int value = 1 + (rand() % 100);
        vec[i] = value;
        std::cout << value << " ";
    }

    std::cout << "\n";

    InsertionSort(vec);

    for (size_t i = 0; i < vec.size(); ++i)
    {
        std::cout << vec[i] << " ";
    }

    std::cout << "\n\n";
}


//==============================================
//MergeSort=====================================

void Merge(std::vector<int>& vec, int left, int mid, int right)
{
    int leftSize = mid - left + 1;
    int rightSize = right - mid;

    std::vector<int> leftArr(leftSize);
    std::vector<int> rightArr(rightSize);

    for (int i = 0; i < leftSize; ++i)
        leftArr[i] = vec[left + i];

    for (int j = 0; j < rightSize; ++j)
        rightArr[j] = vec[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < leftSize && j < rightSize)
    {
        if (leftArr[i] <= rightArr[j])
            vec[k++] = leftArr[i++];
        else
            vec[k++] = rightArr[j++];
    }

    while (i < leftSize)
        vec[k++] = leftArr[i++];

    while (j < rightSize)
        vec[k++] = rightArr[j++];
}

void MergeSort(std::vector<int>& vec, int left, int right)
{
    if (left < right)
    {
        int mid = left + ((right - left) / 2);
        //split container in half
        MergeSort(vec, left, mid);
        MergeSort(vec, mid + 1, right);
        //after splitting merge back together and sort
        Merge(vec, left, mid, right);
    }
}
// left and right would be equivalent to the begin() and end() for iterators
void MergeSortExercise()
{
    std::cout << "Merging Sort\n";
    std::vector<int> vec(20);
    for (int i = 0; i < vec.size(); ++i)
    {
        int value = 1 + (rand() % 100);
        vec[i] = value;
        std::cout << value << " ";

    }
    std::cout << "\n";
    MergeSort(vec, 0, vec.size() - 1);
    for (int i = 0; i < vec.size(); ++i)
    {
        std::cout << vec[i] << " ";
    }
    std::cout << "\n\n";

}

//==============================================
//MergeSort=====================================

//need swap for quick sort;
void Swap(int& a, int& b)
{
    int temp = a;
    a = b;
    b = temp;
}

int Partition(std::vector<int>& vec, int left, int right)
{
    int pivot = vec[right];
    int i = left - 1;
    for (int j = left; j < right; ++j)
    {
        if (vec[j] < pivot)
        {
            ++i;
            Swap(vec[i], vec[j]);
        }
    }
    Swap(vec[i + 1], vec[right]);
    return i + 1;
}

void QuickSort(std::vector<int>& vec, int left, int right)
{
    if (left < right)
    {
        int p = Partition(vec, left, right);
        QuickSort(vec, left, p - 1);
        QuickSort(vec, p + 1, right);
    }
}

void QuickSortExercise()
{
    std::cout << "Quick Sort: \n";
    std::vector<int> vec(20);
    for (int i = 0; i < vec.size(); ++i)
    {
        int value = 1 + (rand() % 100);
        vec[i] = value;
        std::cout << value << " ";
    }
    std::cout << "\n";
    QuickSort(vec, 0, vec.size() - 1);
    for (int i = 0; i < vec.size(); ++i)
    {
        std::cout << vec[i] << " ";
    }
    std::cout << "\n\n";
}

//==============================================
//Bucket Sort=====================================
void BucketSort(std::vector<int>& vec)
{
    const int size = vec.size();
    int maxValue = 0;
    for (int i = 0; i < size; ++i)
    {
        maxValue = std::max(maxValue, vec[i]);
    }
    ++maxValue;
    std::vector<std::vector<int>> buckets(size);
    // add elements to respective buckets

    for (int i = 0; i < vec.size(); ++i)
    {
        int bucketIndex = ((size * vec[i]) / maxValue);
        buckets[bucketIndex].push_back(vec[i]);
    }

    // sorting method for each bucket

    for (int i = 0; i < size; ++i)
    {
        InsertionSort(buckets[i]);
    }

    // combine all buckets back into the container

    int vecIndex = 0;
    for (int i = 0; i < size; ++i)
    {
        for (int j = 0; j < buckets[i].size(); ++j)
        {
            vec[vecIndex] = buckets[i][j];
            ++vecIndex;
        }
    }
}
void BucketSortExercise()
{
    std::cout << "Quick Sort: \n";
    std::vector<int> vec(20);
    for (int i = 0; i < vec.size(); ++i)
    {
        int value = 1 + (rand() % 100);
        vec[i] = value;
        std::cout << value << " ";
    }
    std::cout << "\n";
    BucketSort(vec);
    for (int i = 0; i < vec.size(); ++i)
    {
        std::cout << vec[i] << " ";
    }
    std::cout << "\n\n";
}

//==============================================
//Redix Sort====================================



int main()
{
	srand(time(NULL));
	std::cout << "Sorting!\n";
	InsertionSortExercise();
    std::cout << "\n\n";
    MergeSortExercise();
    std::cout << "\n\n";
    QuickSortExercise();
    std::cout << "\n\n";
    BucketSortExercise();
}
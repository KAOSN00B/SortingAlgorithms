#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>

std::chrono::steady_clock::time_point gStartTime;

void StartAlgorithm()
{
    gStartTime = std::chrono::steady_clock::now();
}

void PrintAlgorithmTime()
{
    auto endTime = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - gStartTime);
    std::cout << "Time (ms): " << duration.count() << "\n";
}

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

void CountingSort(std::vector<int>& vec, int exponent)
{
    std::vector<int> output(vec.size());
    int count[10] = { 0 };

    for (int i = 0; i < vec.size(); ++i)
    {
        // (3268 / 1) % 10 = 8;
        // (3268 / 10) % 10 = 6;
        // (3268 / 100) % 10 = 2;
        int index = (vec[i] / exponent % 10);
        ++count[index];
    }

    for (int i = 1; i < 10; ++i)
    {
        count[i] += count[i - 1];
    }
    //sort based on item value and count to determine the index
    for (int i = vec.size() - 1; i >= 0; --i)
    {
        int index = (vec[i] / exponent) % 10;
        output[count[index] - 1] = vec[i];
        --count[index];
    }
    //set the value
    for (int i = 0; i < vec.size(); ++i)
    {
        vec[i] = output[i];
    }
}

void RadixSort(std::vector<int>& vec)
{
    int maxValue = 0; 
    for (int i = 0; i < vec.size(); ++i)
    {
        maxValue = std::max(maxValue, vec[i]);
    }

    for (int exponent = 1; maxValue / exponent > 0; exponent *= 10)
    {
        CountingSort(vec, exponent);
    }
}

void RadixSortExercise()
{
    std::cout << "Quick Sort: \n";
    std::vector<int> vec(20);
    for (int i = 0; i < vec.size(); ++i)
    {
        int value = 1 + (rand() % 10000);
        vec[i] = value;
        std::cout << value << " ";
    }
    std::cout << "\n";
    RadixSort(vec);
    for (int i = 0; i < vec.size(); ++i)
    {
        std::cout << vec[i] << " ";
    }
    std::cout << "\n\n";
}

void SortingRace()
{
    std::cout << "Sorting Race:\n";
    int vectorSize = 10000;
    std::vector<int> vecA(vectorSize);
    std::vector<int> vecB(vectorSize);
    std::vector<int> vecC(vectorSize);
    std::vector<int> vecD(vectorSize);
    std::vector<int> vecE(vectorSize);

    for (int i = 0; i < vectorSize; ++i)
    {
        int value = 1 + (rand() % 1000000);
        vecA[i] = value;
        vecB[i] = value;
        vecC[i] = value;
        vecD[i] = value;
        vecE[i] = value;
    }

    std::cout << "Insertion Sort:\n\n";
    // PRO: Simple implementation, stable, efficient for small or nearly sorted datasets.
    // CON: O(n^2) time complexity — very slow for large random datasets.
    StartAlgorithm();
    InsertionSort(vecA);
    PrintAlgorithmTime();
    std::cout << "\n";

    std::cout << " Merge Sort:\n";
    // PRO: Guaranteed O(n log n) performance, stable, good for large datasets.
    // CON: Requires extra O(n) memory — not in-place.
    StartAlgorithm();
    MergeSort(vecB, 0, vecB.size() - 1);
    PrintAlgorithmTime();
    std::cout << "\n";

    std::cout << " Qick Sort:\n";
    // PRO: Average O(n log n), in-place, typically fastest comparison sort in practice.
    // CON: Worst case O(n^2) if pivot choice is poor.
    StartAlgorithm();
    QuickSort(vecC, 0, vecC.size() - 1);
    PrintAlgorithmTime();
    std::cout << "\n";

    std::cout << " Bucket Sort:\n";
    // PRO: Can approach O(n) if data is uniformly distributed.
    // CON: Performance depends heavily on distribution; extra memory required.
    StartAlgorithm();
    BucketSort(vecD);
    PrintAlgorithmTime();
    std::cout << "\n";

    std::cout << " Radix Sort:\n";
    // PRO: O(d*n) time; effectively linear for fixed-size integers, non-comparative.
    // CON: Only works for specific data types (e.g., integers), requires extra space.
    StartAlgorithm();
    RadixSort(vecE);
    PrintAlgorithmTime();
    std::cout << "\n";
}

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
    std::cout << "\n\n";
    RadixSortExercise();
    std::cout << "\n\n";

    SortingRace();
}
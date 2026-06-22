#pragma once

extern int comparisonsVector;
extern int comparisonsDeque;

#include <iostream>
#include <vector>
#include <deque>

class PmergeMe
{
    private:
        struct PackNumberVector
        {
            int index;
            int bigger;
            std::vector<PackNumberVector> sequence;
        };
        struct PackNumberDeque
        {
            int index;
            int bigger;
            std::vector<PackNumberDeque> sequence;

            PackNumberDeque() : index(-1), bigger(0) {}
        };   
    public:
        PmergeMe(void);
        PmergeMe(const PmergeMe& copyPmergeMe);
        PmergeMe& operator=(const PmergeMe& copyPmergeMe);
        void checkArgs(const char **&argv);

        //Vector
        void sortVector(std::vector<int>& vec, const char **&argv);
        std::vector<int> mergeVector(std::vector<int>& vec);
        void mergeVectorLowerThan3(std::vector<int>& vec);
        std::vector<PackNumberVector> mergeVectorLoop(std::vector<PackNumberVector> vec);
        std::vector<PackNumberVector> mergeVectorFinalStage(std::vector<PackNumberVector> vec);
        std::vector<PackNumberVector> mergeVectorFord_JohnsonPackNumberVector(std::vector<PackNumberVector> vec);
        std::vector<int> mergeVectorFord_JohnsonInt(std::vector<PackNumberVector> vec);
        void mergeVectorBinarySearch(std::vector<int> &vec, int number);
        void mergeVectorBinarySearch(std::vector<PackNumberVector> &vec, PackNumberVector number);
        void mergeVectorBinarySearch(std::vector<PackNumberVector> &vec, int end, PackNumberVector number);

        //Deque
        void sortDeque(std::deque<int>& deq, const char **&argv);
        std::deque<int> mergeDeque(std::deque<int>& vec);
        void mergeDequeLowerThan3(std::deque<int>& vec);
        std::deque<PackNumberDeque> mergeDequeLoop(std::deque<PackNumberDeque> vec);
        std::deque<PackNumberDeque> mergeDequeFinalStage(std::deque<PackNumberDeque> vec);
        std::deque<PackNumberDeque> mergeDequeFord_JohnsonPackNumberDeque(std::deque<PackNumberDeque> vec);
        std::deque<int> mergeDequeFord_JohnsonInt(std::deque<PackNumberDeque> vec);
        void mergeDequeBinarySearch(std::deque<int> &vec, int number);
        void mergeDequeBinarySearch(std::deque<PackNumberDeque> &vec, PackNumberDeque number);
        void mergeDequeBinarySearch(std::deque<PackNumberDeque> &vec, int end, PackNumberDeque number);



        ~PmergeMe();
};

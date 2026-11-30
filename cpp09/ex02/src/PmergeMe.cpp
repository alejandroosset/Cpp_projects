#include "PmergeMe.hpp"

// Constructors and destructors
PmergeMe::PmergeMe()
{

}

PmergeMe::~PmergeMe()
{

}

//Auxiliar functions
void ParseInput(int ac, char *av[])
{
    char *endptr = NULL;
    long num;
    int i = 1;
    if(ac <= 2)
        throw std::invalid_argument("Invalid number of arguments.");
    while (av[i])
    {
        num = strtol(av[i], &endptr, 10);
        if(*endptr)
            throw std::invalid_argument("The argument is not a number.");
        if(num < 1)
            throw std::invalid_argument("The numbers must be positive.");
        if(num > __INT_MAX__)
            throw std::invalid_argument("The number is outside int range.");
        i++;
    }
}

// Vector functions
void PmergeMe::CreateVec(int ac, char *av[])
{
    int i = 1;
    int id = 1;

    
    while (i < ac - 1)
    {
        Element first;
        Element second;

        first.value = std::atoi(av[i]);
        first.id = id;
        second.value = std::atoi(av[i + 1]);
        second.id = id;

        this->vec.push_back(first);
        this->vec.push_back(second);

        i += 2;
        id++;
    }

    if (i <= ac - 1)
    {
        Element pend;
        pend.value = std::atoi(av[i]);
        pend.id = 0;
        this->vec.push_back(pend);
    }
}

void PmergeMe::SortPairs()
{
    for (size_t i = 0; i + 1 < this->vec.size(); i += 2)
    {
        if (this->vec[i].id == this->vec[i + 1].id
            && this->vec[i].value > this->vec[i + 1].value)
        {
            int tmp = this->vec[i].value;
            this->vec[i].value = this->vec[i + 1].value;
            this->vec[i + 1].value = tmp;
        }
    }
}

std::size_t PmergeMe::findInsertPosition(const std::vector<Element> &chain, std::size_t right, int value)
{
    std::size_t left = 0;
    while (left < right)
    {
        const std::size_t middle = left + (right - left) / 2;
        if (chain[middle].value < value)
            left = middle + 1;
        else
            right = middle;
    }
    return left;
}

std::size_t PmergeMe::findElementPosition(const std::vector<Element> &chain,
    std::size_t id)
{
    for (std::size_t i = 0; i < chain.size(); ++i)
    {
        if (chain[i].id == id)
            return i;
    }
    return chain.size();
}

void PmergeMe::splitPairs(const std::vector<Element> &values, std::vector<Element> &Winners, std::vector<Element> &Losers)
{
    for (std::size_t i = 0; i + 1 < values.size(); i += 2)
    {
        if (values[i].value > values[i + 1].value)
        {
            Winners.push_back(values[i]);
            Losers.push_back(values[i + 1]);
        }
        else
        {
            Winners.push_back(values[i + 1]);
            Losers.push_back(values[i]);
        }
    }
}

void PmergeMe::buildPending(const std::vector<Element> &Winners, const std::vector<Element> &originalWinners, const std::vector<Element> &Losers, std::vector<Element> &pending)
{
    for (std::size_t i = 0; i < Winners.size(); ++i)
    {
        const std::size_t pair = findElementPosition(originalWinners,
            Winners[i].id);
        pending.push_back(Losers[pair]);
    }
}

void PmergeMe::insertPending(std::vector<Element> &chain, const std::vector<Element> &pending, const std::vector<Element> &Winners)
{
    std::size_t inserted = 1;
    std::size_t previousJacob = 1;
    std::size_t jacob = 3;

    while (inserted < pending.size())
    {
        const std::size_t end = jacob < pending.size()
            ? jacob : pending.size();

        for (std::size_t index = end; index > inserted; --index)
        {
            const std::size_t current = index - 1;
            std::size_t right = chain.size();

            if (current < Winners.size())
            {
                const std::size_t winner = findElementPosition(chain,
                    Winners[current].id);
                right = winner;
            }

            const std::size_t position = findInsertPosition(chain,
                right, pending[current].value);
            chain.insert(chain.begin() + position, pending[current]);
        }

        inserted = end;
        if (inserted == pending.size())
            break;

        const std::size_t maximum = std::numeric_limits<std::size_t>::max();
        const std::size_t next = previousJacob > (maximum - jacob) / 2
            ? pending.size() : jacob + 2 * previousJacob;
        previousJacob = jacob;
        jacob = next;
    }
}

void PmergeMe::sortVector(std::vector<Element> &values)
{
    if (values.size() < 2)
        return;

    std::vector<Element> Winners;
    std::vector<Element> Losers;
    splitPairs(values, Winners, Losers);

    const std::vector<Element> originalWinners(Winners);
    sortVector(Winners);

    std::vector<Element> pending;
    buildPending(Winners, originalWinners, Losers, pending);

    if (values.size() % 2 != 0)
        pending.push_back(values.back());

    std::vector<Element> chain(Winners);
    chain.insert(chain.begin(), pending[0]);
    insertPending(chain, pending, Winners);
    values.swap(chain);
}

void PmergeMe::printPairs() const
{
    for (size_t i = 0; i + 1 < this->vec.size(); i += 2)
    {
        if (this->vec[i].id == this->vec[i + 1].id)
            std::cout << "Pair " << this->vec[i].id << ": "
                      << this->vec[i].value << " "
                      << this->vec[i + 1].value << '\n';
    }

    if (!this->vec.empty() && this->vec.back().id == 0)
        std::cout << "Pair 0: " << this->vec.back().value << '\n';
}

void PmergeMe::run(int ac, char *av[])
{
    ParseInput(ac, av);
    this->CreateVec(ac, av);
    sortVector(this->vec);
    for (std::size_t i = 0; i < this->vec.size(); i++)
        std::cout << i << "Result: " << this->vec[i].id << ": " << this->vec[i].value << std::endl;
}
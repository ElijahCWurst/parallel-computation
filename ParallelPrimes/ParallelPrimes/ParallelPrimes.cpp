#include <iostream>
#include <thread>
#include <mutex>
#include <chrono> // timing things
#include <vector>
#include <cstdint>
#include <fstream>
#include <future>
#include <cmath>
#include <string>
#include <iomanip>

std::vector<int64_t> calculatePrimes(int, int, size_t);
void setInitialPrimes(int);
bool isPrime(int);
void outputPrimes(bool, std::vector<int64_t>&);
void print_usage();
std::vector<int64_t> calculatePrimesSieve(int64_t);

std::vector<int64_t> initial_primes = { 2 };
int thread_count = 12;

int main(int argc, char* argv[])
{
	int loop = 1;
	bool isParallel = false;
	bool isSieve = false;
	bool isToFile = true;
	int64_t max = 20000000; // 20 mil is designated in the problem
	std::vector<std::string> args(argv + 1, argv + argc);

	for (size_t i = 0; i < args.size(); ++i) {
		if (args[i] == "--help") {
			print_usage();
			return 0;
		}
		if (args[i] == "-p") {
			isParallel = true;
			std::cout << "[Config] Parallel mode using async enabled.\n";
		}
		if (args[i] == "-s") {
			isSieve = true;
			std::cout << "[Config] Serial Sieve algorithm enabled.\n";
		}
		if (args[i] == "-c") {
			isToFile == false;
			std::cout << "[Config] Output will be sent to console. (not recommended for anything over 1000.)\n";
		}
		if (args[i] == "-t") {
			if (i + 1 < args.size()) {
				try {
					thread_count = std::stoi(args[i + 1]);
					std::cout << "[Config] Thread count set to " << thread_count << std::endl;
					++i;
				}
				catch (const std::invalid_argument& e) {
					std::cerr << "Error: Invalid number provided for -t option." << std::endl;
					return 1; // Exit with an error code
				}
				catch (const std::out_of_range& e) {
					std::cerr << "Error: Number for -t is out of range." << std::endl;
					return 1; // Exit with an error code
				}
			}
			else {
				std::cerr << "Error: -t option requires a number." << std::endl;
				return 1; // Exit with an error code
			}
		}
		if (args[i] == "-l") {
			if (i + 1 < args.size()) {
				try {
					loop = std::stoi(args[i + 1]);
					std::cout << "[Config] Loop set to " << loop << std::endl;
					++i;
				}
				catch (const std::invalid_argument& e) {
					std::cerr << "Error: Invalid number provided for -l option." << std::endl;
					return 1; // Exit with an error code
				}
				catch (const std::out_of_range& e) {
					std::cerr << "Error: Number for -l is out of range." << std::endl;
					return 1; // Exit with an error code
				}
			}
			else {
				std::cerr << "Error: -l option requires a number." << std::endl;
				return 1; // Exit with an error code
			}
		}
		if (args[i] == "-m") {
			if (i + 1 < args.size()) {
				try {
					max = std::stoll(args[i + 1]);
					std::cout << "[Config] Max number set to " << max << std::endl;
					++i;
				} 
				catch (const std::invalid_argument& e) {
					std::cerr << "Error: Invalid number provided for -m option." << std::endl;
					return 1; // Exit with an error code
				} 
				catch (const std::out_of_range& e) {
					std::cerr << "Error: Number for -m is out of range." << std::endl;
					return 1; // Exit with an error code
				}
			}
			else {
				std::cerr << "Error: -m option requires a number." << std::endl;
				return 1; // Exit with an error code
			}
		}
	}

	std::vector<int64_t> all_primes;
	std::vector<std::double_t> numsToAvg;

	for (int j = 0; j < loop; ++j) {
		initial_primes.assign({ 2 });
		all_primes.clear();

		
		auto timeStart = std::chrono::high_resolution_clock::now(); // auto here is a time_point

		if (isSieve) {
			all_primes = calculatePrimesSieve(max);
			
		} else {
			setInitialPrimes(std::sqrt(max) * 1.1);

			size_t reserveAmount = static_cast<size_t>((max / log(max)) * 1.5); //1.5 adds buffer just in case, this is estimating the size so the vector doesn't have to grow.
			std::vector<std::future<std::vector<int64_t>>> future_primes;
			int64_t rangePerThread = max / thread_count;

			all_primes.reserve(reserveAmount);

			if (isParallel) {
				for (int i = 0; i < thread_count; ++i) {
					int64_t start = i * rangePerThread + 1;
					int64_t end = (i == thread_count - 1) ? max : ((i * rangePerThread) + rangePerThread);
					future_primes.push_back(std::async(calculatePrimes, start, end, (reserveAmount / thread_count)));
				}
				for (auto& f : future_primes) {
					std::vector<int64_t> p = f.get();
					all_primes.insert(all_primes.end(), p.begin(), p.end());
				}
			}
			else {
				all_primes = calculatePrimes(0, max, reserveAmount);
			}

		}
		auto timeEnd = std::chrono::high_resolution_clock::now(); // auto here is a time_point
		std::chrono::duration<double> algorithmTime = timeEnd - timeStart;

		std::cout << "Completion Time: " << std::setw(8) << std::left << algorithmTime.count() << " seconds. (" << algorithmTime.count() * 1000 << "ms)\n";
		numsToAvg.push_back(algorithmTime.count());
	}

	std::cout << "Number of primes: " << all_primes.size() << std::endl;
	
	double_t average = 0;

	for (double_t n : numsToAvg) {
		average += n;
	}
	average = average / numsToAvg.size();

	std::cout << "Average time: " << average * 1000 << "ms\n";

	outputPrimes(isToFile, all_primes);

}

// This function should be checking the mod of every value in 
bool isPrime(int num) {
	long limit = sqrt(num);
	long val;
	long i = 0;
	while ((i < initial_primes.size()) && ((val = initial_primes[i]) <= limit)) {
		if (num % val == 0) {
			return false;
		}
		++i;
	}
	return true;
}

void setInitialPrimes(int max) {
	for (int i = 3; i < max; ++i) {
		if (isPrime(i)) {
			initial_primes.push_back(i);
		}
	}
}

std::vector<int64_t> calculatePrimes(int min, int max, size_t reserve_amount) {
	std::vector<int64_t> local_primes;
	local_primes.reserve(reserve_amount);

	if (min < 2) {
		min = 2;
	}

	for (int i = min; i < max; ++i) {
		if (isPrime(i)) {
			local_primes.push_back(i);
		}
	}

	return local_primes;
}

void outputPrimes(bool toFile, std::vector<int64_t>& primes_list) {
	
	if (toFile) {
		std::ofstream file("primes.txt");
		for (int p : primes_list) {
			file << p << "\n";
		}
	}
	else {
		for (int p : primes_list) {
			std::cout << p << "\n";
		}
	}
}


std::vector<int64_t> calculatePrimesSieve(int64_t max) {
	// Create a boolean vector "is_prime" initialized to true.
	std::vector<bool> is_prime(max + 1, true);
	is_prime[0] = is_prime[1] = false; // 0 and 1 are not prime numbers

	// The outer loop only needs to go up to sqrt(max)
	for (int64_t p = 2; p * p <= max; ++p) {
		// If is_prime[p] is still true, then it is a prime
		if (is_prime[p]) {
			// Mark all multiples of p as not prime.
			// Start marking from p*p, as smaller multiples were already handled.
			for (int64_t i = p * p; i <= max; i += p)
				is_prime[i] = false;
		}
	}

	// Collect all the prime numbers
	std::vector<int64_t> primes;
	// You can reserve here as well if you want, using the same formula
	primes.reserve(static_cast<size_t>((max / log(max)) * 1.2));
	for (int64_t p = 2; p <= max; ++p) {
		if (is_prime[p]) {
			primes.push_back(p);
		}
	}
	return primes;
}

void print_usage() {
	std::cout << "Usage: ./prime_calculator [options]\n\n"
		<< "Options:\n"
		<< "  -m <number>    Set the maximum number to check for primes (default: 20,000,000).\n"
		<< "  -l <number>    Loop the program n times\n"
		<< "  -t <number>    Modify thread count used.\n"
		<< "  -p             Parallelize the program using threads and async\n"
		<< "  -c             Print the prime numbers directly to the console instead of a file.\n"
		<< "  -s             Run program using Sieve algorithm.\n"
		<< "  --help         Display this help message.\n";
}
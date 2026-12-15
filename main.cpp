// CIS 5 Final Project
// Programming Concepts and Methodology I
// Moreno Valley College, Fall 2026
// Student name: Freesia Garcia
//
// Write your program in this file. Your program must use variables,
// if/else, a loop, functions, at least one array, a pointer, a
// reference, std::string, a struct, iostream, iomanip (including setw),
// and one additional library from Week 15: fstream, cctype, or rand.
// Classes, the vector container, and images are not allowed.

#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>


// Strings store the title and artist
// and double stores decimal ratings

struct Song {
  std::string title;
  std::string artist;
  double rating;
};


void getSongs(Song songs[], int n) {
  for (int i = 0; i < n; i++) {
    std::cout << "\nSong " << i + 1 << "\n";

    std::cout << "Title: ";
    std::getline(std::cin, songs[i].title);

    std::cout << "Artist: ";
    std::getline(std::cin, songs[i].artist);

    while (true) {
      std::cout << "Rating (1.0-10.0): ";

      if (std::cin >> songs[i].rating) {
        if (songs[i].rating >= 1.0 && 
          songs[i].rating <= 10.0) {
        
          std::cin.ignore(1000, '\n');
          break;

        } else {
          std::cout << "Please enter a rating from 1.0 to 10.0.\n";
        }

      } else {
        std::cout << "Invalid input. Please enter a number.\n";
        std::cin.clear();
      }
      
      std::cin.ignore(1000, '\n');

    }
  }
}

// Calculate the average rating of all the songs
double average(const Song songs[], int n) {
  if (n <=0 ) {
    return 0.0;
  }

  double sum = 0.0;
  for (int i = 0; i < n; i++) {
    sum += songs[i].rating;
  }

  return sum / n;
}

// Find hi and lo ratings using references

void minMax(const Song songs[], int n, double& lo, double& hi) {
  if (n <= 0) {
    lo = 0.0;
    hi = 0.0;
    return;
  }

  lo = songs[0].rating;
  hi = songs[0].rating;

  for (int i = 1; i < n; i++) {
    if (songs[i].rating < lo) {
      lo = songs[i].rating;
    }

    if (songs[i].rating > hi) {
      hi = songs[i].rating;
    }
  }
}


// Count songs rated 8.0 or higher with a pointer!
void countFav(const Song songs[], int n, int* favorites) {
  int count = 0;
  for (int i = 0; i < n; i++) {

    if (songs[i].rating >= 8.0) {
      count++;
    }
  }

  if (favorites != nullptr) {
    *favorites = count;
  }
}

// Display of the music report

void printReport(const Song songs[], int n, double avg, double lo, double hi, int favorites) {

  std::cout << "\n======== MUSIC REPORT ========\n\n";

  std::cout << std::left
            << std::setw(25) << "Song"
            << std::setw(25) << "Artist"
            << "Rating\n";

  std::cout << "----------------------------\n";

  std::cout << std::fixed << std::setprecision(1);

  for (int i = 0; i < n; i++) {
    std::cout << std::left
              << std::setw(25) << songs[i].title
              << std::setw(25) << songs[i].artist
              << songs[i].rating << "\n";
  }

  std::cout << "\nAverage Rating: " << avg << "\n";
  std::cout << "Lowest Rating: " << lo << "\n";
  std::cout << "Highest Rating: " << hi << "\n";
  std::cout << "Songs with an 8.0+ rating: " << favorites << "\n";
}

// Save the report to a text file
void saveReport(const Song songs[], int n, double avg, double lo, double hi, int favorites) {

  std::ofstream file("music-report.txt");

  if (!file.is_open()) {
    std::cout << "Error opening file.\n";
    return;
  }

  file << "\n==================== MUSIC REPORT ==================== \n\n";

  file << std::left
       << std::setw(25) << "Song"
       << std::setw(25) << "Artist"
       << "Rating\n";
  file << "--------------------------------------------------------\n";

  file << std::fixed << std::setprecision(1);

  for (int i=0; i < n; i++) {
    file << std::left
         << std::setw(25) << songs[i].title
         << std::setw(25) << songs[i].artist
         << songs[i].rating << "\n";
  }

  file << "\nAverage Rating: " << avg << "\n";
  file << "Lowest Rating: " << lo << "\n";
  file << "Highest Rating: " << hi << "\n";
  file << "Songs with an 8.0+ rating: " << favorites << "\n";

  file.close();

  std::cout<< "\nReport saved to music-report.txt\n";
}


int main() {

  const int N = 5;

  Song songs[N];

  std::cout << "===== MUSIC RATING TRACKER =====\n";

  getSongs(songs, N);
  
  double avg = average(songs, N);

  double lo = 0.0;
  double hi = 0.0;

  minMax(songs, N, lo, hi);

  int favorites = 0;

  countFav(songs, N, &favorites);

  printReport(songs, N, avg, lo, hi, favorites);
  saveReport(songs, N, avg, lo, hi, favorites);

  return 0;
}

/***********************
* Платонова Софья      *
* Исключения           *
* Вариант 19           *
***********************/

#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

int parseMinutes(string& inputLine) {
  size_t processedChars = 0;
  int parsedMinutes = stoi(inputLine, &processedChars);
  if (processedChars != inputLine.size()) {
    throw invalid_argument("There are extra characters after the number");
  }
  return parsedMinutes;
}

int calculateLessonDuration(int startMinute, int finishMinute) {
  if (startMinute < 0 || startMinute > 1440) {
    throw out_of_range("The start time must be from 0 to 1440");
  }
  if (finishMinute < 0 || finishMinute > 1440) {
    throw out_of_range("The end time must be from 0 to 1440"); 
  }
  if (finishMinute <= startMinute) {
    throw logic_error("The end time must be later than the start time"); 
  }
  return finishMinute - startMinute;
}

int main() {
  try {
    string startLine, finishLine;

    cout << "Enter the lesson start time (in minutes, from 0 to 1440): ";
    if (!getline(cin, startLine)) {
      throw runtime_error("Start time was not entered");
    }

    cout << "Enter the lesson end time (in minutes, from 0 to 1440): ";
    if (!getline(cin, finishLine)) {
      throw runtime_error("End time was not entered");
    }

    int startMinute = parseMinutes(startLine);
    int finishMinute = parseMinutes(finishLine);

    int lessonMinutes = calculateLessonDuration(startMinute, finishMinute);
    cout << "Lesson duration: " << lessonMinutes << " min.\n";

    if (lessonMinutes > 90) {
      cout << "Warning: the lesson lasts longer than 90 minutes\n";
    }
  }
  catch (invalid_argument& numberError) {
    cerr << "Invalid number format: " << numberError.what() << '\n';
    return 1;
  }
  catch (out_of_range& rangeError) {
    cerr << "Invalid value: " << rangeError.what() << '\n';
    return 1;
  }
  catch (logic_error& orderError) {
    cerr << "Wrong order of time marks: " << orderError.what() << '\n';
    return 1;
  }
  catch (exception& generalError) {
    cerr << "Could not complete the operation: " << generalError.what() << '\n';
    return 1;
  }
}

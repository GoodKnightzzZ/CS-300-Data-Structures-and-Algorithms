# CS-300 | Data Structures and Algorithms

**Gabriel Gianetta**  
Bachelor of Science in Computer Science  
Southern New Hampshire University (SNHU)

## Project Overview

This repository showcases my work in data structures and algorithms through the design and development of a C++ academic advising application for ABCU. The application allows academic advisors to load curriculum data, display courses in alphanumeric order and retrieve individual course information and prerequisites.

The projects demonstrate the progression from evaluating data structures and designing pseudocode to implementing and testing a functional application.

## Technical Skills

- C++ programming
- Object-oriented programming
- Vectors, linked lists, hash tables, and binary search trees
- Searching and sorting algorithms
- Recursive and iterative algorithms
- Big O notation and complexity analysis
- Runtime and memory analysis
- CSV file parsing and data validation
- Dynamic memory management
- Error handling and functional testing
- Eclipse IDE and GCC compiler

## Portfolio Artifacts

### Project One - Runtime and Memory Analysis

An evaluation of vectors, hash tables and binary search trees based on their runtime complexity, memory requirements and suitability for an academic advising application. The document includes pseudocode, detailed runtime analysis tables and a recommendation supported by the requirements of the application.

### Project Two - ABCU Advising Assistance Program

A menu-driven C++ application implementing a binary search tree to organize and retrieve curriculum information.

Key features include:

- Loading and validating course information from a CSV file.
- Displaying courses in alphanumeric order through in-order traversal.
- Retrieving course titles and prerequisite information.
- Supporting case-insensitive course searches.
- Detecting duplicate courses and missing prerequisite references.
- Preserving previously loaded data when a new file fails validation.
- Releasing dynamically allocated memory when the program terminates.

## Project Reflection

**What was the problem you were solving in the projects for this course?**

The goal was to develop a program that would help academic advisors at ABCU access course information without having to manually search through curriculum records. The advisors needed to be able to view an organized list of courses and look up individual courses along with their prerequisites. Beyond getting the program to work, I also needed to determine which data structure would be most appropriate for those tasks.

**How did you approach the problem? Consider why data structures are important to understand.**

I started by considering how the advisors would actually use the application. I compared vectors, hash tables and binary search trees, looking at their runtime, memory requirements, and how each would handle searching and displaying courses. I ultimately chose a binary search tree because an in-order traversal could produce the course list without requiring a separate sorting operation. This course helped me understand that choosing a data structure is less about finding the fastest one overall and more about finding one that makes sense for the problem being solved.

**How did you overcome any roadblocks you encountered while going through the activities or project?**

There were a few roadblocks throughout the course, ranging from configuring my C++ development environment to troubleshooting the programs themselves. One particular issue in Project Two occurred when my validation logic rejected legitimate courses because their optional prerequisite fields were empty. I corrected the program to distinguish between required and optional information and tested it again. Breaking the program into smaller sections and testing each part individually made it much easier to identify where things were going wrong.

**How has your work on this project expanded your approach to designing software and developing programs?**

Before this course, I was more concerned with whether my programs produced the expected results. Now I find myself paying more attention to how those results are achieved, how much memory is being used and what might happen as the amount of data increases. For example, although the binary search tree worked well for this application, I recognize that an unbalanced tree could become inefficient with a larger or differently ordered dataset. Understanding those limitations has made me more deliberate about the decisions I make before writing code.

**How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?**

I've become more conscious of how I organize my code and separate responsibilities between functions. Using descriptive names, keeping functions focused on specific tasks and writing comments that explain the purpose of the code have made it easier to revisit and troubleshoot my work. I also try to consider situations outside of normal program operation, such as invalid input or a failed attempt to load a file. I want my programs to be understandable not only to someone else reading them, but also to myself when I return to them months or even years later.

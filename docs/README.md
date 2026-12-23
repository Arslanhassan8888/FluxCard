# Flux Deck – C++ Card Game

## 1. Project Overview

Flux Deck is a card game developed in C++ as part of the Level 6 Advanced Programming module. The project extends an existing prototype provided by the tutor into a complete, playable card game between a human player and a computer opponent.

The application aims to demonstrate object-oriented programming, modular software design, pointers, dynamic memory management, data structures, algorithms and professional software development practices.

## 2. Project Objectives

- Analyse and improve the original supplied prototype.
- Implement the complete Flux Deck game rules.
- Generate a complete deck of 50 unique cards.
- Implement human and computer card selection.
- Develop a scoring system and game progression.
- Apply appropriate object-oriented programming principles.
- Demonstrate safe pointer and memory management.
- Produce readable, reusable and maintainable code.
- Test functionality throughout development.
- Document technical decisions and improvements through Git.

## 3. Functional Requirements

- Generate 50 unique cards.
- Support five planetary suits: Mercury, Venus, Mars, Jupiter and Saturn.
- Support letter values from A to E.
- Support positive and negative charges.
- Shuffle the deck before dealing cards.
- Deal five cards to each player.
- Allow the human player to select a card.
- Allow the computer player to make tactical decisions.
- Implement all three stages of the official game rules.
- Apply different rules to odd and even rounds.
- Calculate and display round results.
- Maintain player scores.
- Remove played cards from player hands.
- Draw replacement cards after each round.
- Maintain a discard pile.
- Rebuild and shuffle the deck when required.
- Determine and display the overall winner.

The proposed winning condition is the first player to reach
10 points, subject to final confirmation of the game rules.

## 4. Non-Functional Requirements

### Maintainability

The application will use a modular structure with clear
separation of responsibilities.

### Reusability

Classes and functions will be designed for reuse where
appropriate, avoiding unnecessary code duplication.

### Reliability

Input validation, boundary checks and appropriate error
handling will reduce unexpected behaviour.

### Scalability and Extensibility

The application structure will support future improvements
without requiring significant changes to unrelated components.

### Memory Safety

Pointer ownership, object lifetime and dynamic memory
management will be considered throughout development.

### Usability

The application will provide clear instructions, readable
card information and understandable feedback to the player.

### Testability

Game logic and supporting components will be designed
to support independent and repeatable testing.

## 5. Technologies and Tools

| Technology | Purpose |
|------------|---------|
| C++20 | Main development language |
| Visual Studio | Development environment |
| Git | Version control |
| GitHub | Source code repository |
| GitHub Desktop | Repository management |
| PowerShell | Compilation and manual testing |
| Markdown | Project documentation |
| Doxygen-style comments | Source code documentation |
| UML | Object-oriented software design |

C++14 was used separately to test the original supplied
prototype without modifying its source code.

Additional testing tools will be selected as development
progresses.

## 6. Coding Standards

The following standards will be applied throughout development:

- Meaningful and consistent naming conventions.
- Clear and beginner-friendly C++ code.
- British English in comments and documentation.
- Doxygen-style documentation comments.
- Consistent indentation and formatting.
- Small functions with clear responsibilities.
- Separation of declaration and implementation files.
- Appropriate use of const and references.
- Avoidance of unnecessary global variables.
- Avoidance of magic numbers.
- Input validation and defensive programming.
- Safe pointer and resource management.

## 7. Software Design Principles

The application will consider the following principles
where appropriate:

- Object-oriented programming.
- Encapsulation.
- Abstraction.
- Inheritance.
- Polymorphism.
- Composition and aggregation.
- Single Responsibility Principle.
- Separation of concerns.
- Modularity.
- Low coupling and high cohesion.

Programming techniques will be selected according to their
suitability rather than introduced unnecessarily.

## 8. Project Documentation

- [Development Log](development-log.md)
- [Testing Documentation](../testing/testing.md)
- [Design Diagrams](diagrams/)
- [Testing Evidence](../testing/evidence/)
- [Automated Tests](../testing/automated/)

The development log will document technical decisions,
alternative approaches, implementation changes, ADRs,
Git commits and critical evaluation.

The testing documentation will record test objectives,
expected results, actual results, errors, corrective
actions and supporting evidence.

## 9. Development Process

Development will follow an incremental approach:

1. Analyse the existing implementation.
2. Identify requirements and limitations.
3. Consider alternative technical approaches.
4. Record significant architectural decisions.
5. Implement small, focused improvements.
6. Build and test the application.
7. Record testing evidence.
8. Make meaningful Git commits.
9. Update development documentation.
10. Critically evaluate the improvements.

## 10. Development Roadmap

- [x] Preserve the original supplied code in Git.
- [x] Create the initial Card class declaration.
- [x] Implement the Card constructor and getters.
- [x] Perform initial baseline compilation and execution.
- [x] Establish the documentation folder structure.
- [ ] Analyse and document baseline testing results.
- [ ] Resolve compatibility issues with C++20.
- [ ] Integrate the Card class into the application.
- [ ] Improve deck generation and shuffling.
- [ ] Improve pointer and memory management.
- [ ] Implement player hands.
- [ ] Implement the three game stages.
- [ ] Implement computer tactical decisions.
- [ ] Implement scoring and game progression.
- [ ] Implement discard pile and deck recycling.
- [ ] Improve input validation and user experience.
- [ ] Complete automated and manual testing.
- [ ] Complete technical diagrams.
- [ ] Perform final evaluation.

## 11. Academic Integrity

The original prototype was supplied by the module tutor
and forms the starting point for this project.

Original work and subsequent improvements will be
distinguished through Git history and development
documentation.

External resources and AI assistance will be acknowledged
in accordance with the assessment requirements.

## 12. Project Status

Currently in initial development.

The original prototype has been compiled and executed
successfully using C++14. Compatibility issues with C++20
and limitations within the original implementation have
been identified and will be addressed incrementally.
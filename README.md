# Blood Donor Finder

CS214 Data Structures and Algorithms semester project (Fall 2026, GIKI).

A C++ console application that keeps a database of blood donors, lets hospitals post blood
requests (emergencies first), finds compatible and eligible donors in the nearest city, and
saves everything to files. All data structures are written by the team (no STL containers).

## Team

| Member | Area | Files |
| --- | --- | --- |
| Member 1 | Donors, login, menus | `main.cpp`, `Config.h`, `Date`, `Donor`, `DonorList`, `HashMap` |
| Member 2 | Hospitals and requests | `Request`, `Queues`, `ContactRotation` |
| Member 3 | Finding donors | `Compatibility`, `CityGraph`, `LocationTree` |
| Member 4 | History, reports, saving | `Stacks`, `Sorting`, `FileManager` |

## Build and run

Run from the repository root (the program reads and writes `data/`):

```bash
g++ -std=c++17 src/*.cpp -o BloodDonorFinder
./BloodDonorFinder
```

Admin login: ID `admin`, password `admin123`.

## Structure

```text
src/    one .h / .cpp pair per class
data/   donors.txt, hospitals.txt, requests.txt, history.txt, map.txt
```

## Workflow

Never commit directly to `main`. Create a branch per feature, open a pull request, and get one
approval before merging.

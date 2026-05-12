CXX = g++
CXXFLAGS = -std=c++11 -O2 -Wall -fopenmp

GEN = sudoku_board
SOLVER = solve_sudoku
CP_SOLVER = constraint_solver
OMP_SOLVER = constraint_solver_omp
NORVIG_SOLVER = norvig_solver
NORVIG_OMP_SOLVER = norvig_solver_omp

GEN_SRC = sudoku_board.cpp
SOLVER_SRC = solve_sudoku.cpp
CP_SRC = constraint_solver.cpp
OMP_SRC = constraint_solver_omp.cpp
NORVIG_SRC = norvig_solver.cpp
NORVIG_OMP_SRC = norvig_solver_omp.cpp

all: $(GEN) $(SOLVER) $(CP_SOLVER) $(OMP_SOLVER) $(NORVIG_SOLVER) $(NORVIG_OMP_SOLVER)

$(GEN): $(GEN_SRC)
	$(CXX) $(CXXFLAGS) $(GEN_SRC) -o $(GEN)

$(SOLVER): $(SOLVER_SRC)
	$(CXX) $(CXXFLAGS) $(SOLVER_SRC) -o $(SOLVER)

$(CP_SOLVER): $(CP_SRC)
	$(CXX) $(CXXFLAGS) $(CP_SRC) -o $(CP_SOLVER)

$(OMP_SOLVER): $(OMP_SRC)
	$(CXX) $(CXXFLAGS) $(OMP_SRC) -o $(OMP_SOLVER)

$(NORVIG_SOLVER): $(NORVIG_SRC)
	$(CXX) $(CXXFLAGS) $(NORVIG_SRC) -o $(NORVIG_SOLVER)

$(NORVIG_OMP_SOLVER): $(NORVIG_OMP_SRC)
	$(CXX) $(CXXFLAGS) $(NORVIG_OMP_SRC) -o $(NORVIG_OMP_SOLVER)

run-gen:
	./$(GEN) $(ARGS)

run-solve:
	./$(SOLVER)

run-cp:
	./$(CP_SOLVER)

run-omp:
	./$(OMP_SOLVER)

run-norvig:
	./$(NORVIG_SOLVER)

run-norvig-omp:
	./$(NORVIG_OMP_SOLVER)

clean:
	rm -f $(GEN) $(SOLVER) $(CP_SOLVER) $(OMP_SOLVER) $(NORVIG_SOLVER) $(NORVIG_OMP_SOLVER)
CXX = g++
CXXFLAGS = -std=c++11 -O2 -Wall -fopenmp

GEN = sudoku_board
SOLVER = solve_sudoku
CP_SOLVER = constraint_solver
OMP_SOLVER = constraint_solver_omp

GEN_SRC = sudoku_board.cpp
SOLVER_SRC = solve_sudoku.cpp
CP_SRC = constraint_solver.cpp
OMP_SRC = constraint_solver_omp.cpp

all: $(GEN) $(SOLVER) $(CP_SOLVER) $(OMP_SOLVER)

$(GEN): $(GEN_SRC)
	$(CXX) $(CXXFLAGS) $(GEN_SRC) -o $(GEN)

$(SOLVER): $(SOLVER_SRC)
	$(CXX) $(CXXFLAGS) $(SOLVER_SRC) -o $(SOLVER)

$(CP_SOLVER): $(CP_SRC)
	$(CXX) $(CXXFLAGS) $(CP_SRC) -o $(CP_SOLVER)

$(OMP_SOLVER): $(OMP_SRC)
	$(CXX) $(CXXFLAGS) $(OMP_SRC) -o $(OMP_SOLVER)

run-gen:
	./$(GEN) $(ARGS)

run-solve:
	./$(SOLVER)

run-cp:
	./$(CP_SOLVER)

run-omp:
	./$(OMP_SOLVER)

clean:
	rm -f $(GEN) $(SOLVER) $(CP_SOLVER) $(OMP_SOLVER)
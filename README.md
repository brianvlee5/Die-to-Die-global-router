# Die-to-Die Global Router (A* Search)

![Language](https://img.shields.io/badge/Language-C%2B%2B11-blue.svg)
![Platform](https://img.shields.io/badge/Platform-Linux-lightgrey.svg)
![EDA](https://img.shields.io/badge/Area-Physical%20Design-orange.svg)

## 📖 Introduction
This project implements a **Die-to-Die Global Router** that determines the approximate paths for signal nets connecting corresponding bumps across two chips. 

Global Routing (GR) is a critical step in the IC design flow. Instead of specifying the exact placement of wires, this router assigns routing resources across a rectangular grid of **GCells** to provide a high-quality "coarse routing solution" for subsequent Detailed Routing (DR). The primary objective is to find a minimum-cost path that minimizes wire length and cell costs while strictly avoiding edge congestion (overflow).

---

## 🚀 Key Features
* **A star Search Pathfinding**: Utilizes the A* search algorithm to efficiently find optimal paths. Nodes are expanded based on the evaluation function $f(n)=g(n)+h(n)$, balancing actual path cost and heuristic estimates. 
* **Congestion Awareness**: Simulates routing congestion using edge capacities. The router actively avoids congested areas by penalizing overflow nets.
* **Layer & Direction Constraints**: Strictly adheres to restricted routing directions to simulate real-world manufacturing rules:
    * **M1 (Metal 1)**: Vertical routing only.
    * **M2 (Metal 2)**: Horizontal routing only.

---

## 📊 Performance & Results

The table below summarizes the routing performance across all testcases (3 public, 2 hidden). The primary objective is to minimize the **Cost (`Cost`)**, which balances total wire length, via/cell costs, overflow penalties, and runtime efficiency.

| Benchmark | Routing Area | # Nets (Bumps) | Wire Length (WL) | Overflow (OV) | Runtime (s) | Weighted Cost |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **public_case1** | $180 \times 120$ | 6 | 860 | 0 | 0.001s | **1906.91** |
| **public_case2** | $300 \times 200$ | 10 | 2,140 | 0 | 0.001s | **9046.23** |
| **public_case3** | $1710 \times 1140$ | 57 | 7,6410 | 7,725 | 0.23s | **9.46e5** |
| **hidden_case1** | $19500 \times 27000$ | 500 | 1.57e7 | 7.37e7 | 254s | **7.43e9** |
| **hidden_case2** | $18681 \times 25866$ | 479 | 1.44e7 | 3.47e7 | 210s | **3.52e9** |

*Note: Grid Dimension represents the total routing area divided by the grid width/height.*


---

## ⚙️ Specifications & Constraints
The router operates under specific design rules and calculates routing costs based on a comprehensive penalty formula.

### Routing Constraints
* All nets provided in the input must be fully routed.
* Routing is strictly confined within the defined routing area boundaries.
* Every net must start and end on the **M1** layer.
* Vias must be placed when transitioning between M1 and M2 layers.

### Cost Formulation
The optimization target is to minimize the cost (`Cost`), which evaluates wire length ($WL$), overflow ($OV$), cell cost, and via cost.

**1. Cost Calculation:**
$$Cost=\alpha\cdot WL_{total}+\beta\cdot OV_{total}+\gamma\cdot cellCost_{total}+\delta\cdot viaCost_{total}$$

**2. Overflow Penalty:**
$$OV=(netNum-edgecapacity)\cdot 0.5\cdot\max(cellCost_{initial})$$


*(Maximum execution time allowed per test case is 1200 seconds)*

---

## 🛠️ Build & Usage

### Prerequisites
* GCC/Clang supporting C++11 or higher
* GNU Make
* Linux environment

### Compilation
Navigate to the project root and run the make command:

    make

This will generate the executable named `D2DGRter`.

### Execution
The program requires four arguments: the GridMap, GCell capacities, Cost weights, and the output log file path.

    ./D2DGRter <input.gmp> <input.gcl> <input.cst> <output.lg>

* `<input.gmp>`: Defines the routing area, chip locations, and bump coordinates.
* `<input.gcl>`: Defines the left and bottom edge capacity for each GCell.
* `<input.cst>`: Defines cost parameters ($\alpha, \beta, \gamma, \delta$), via costs, and cell costs.
* `<output.lg>`: The destination file for the generated routing paths.

---

## 📂 File Formats Example

### 1. GridMap Input (`.gmp`)
Coordinates of chips and bumps are relative to the lower-left of the routing area and corresponding chips, respectively.

    .ra               // routing area: <lowerleft X> <lowerleft Y> <width> <height>
    15 40 410 310
    .g                // grid information: <grid width> <grid height>
    10 10
    .c                // chip1 information  
    20 0 100 160
    .b                // bump information of chip1: <bumpIdx> <LL X> <LL Y>
    1 50 110

### 2. GCell Input (`.gcl`)
Provides left and bottom edge capacities in raster scan order.

    .ec        // edge capacity: <leftEdgeCapacity> <bottomEdgeCapacity>
    3 3        // gcell 1
    4 3        // gcell 2

### 3. Cost Input (`.cst`)
Provides the weights and the specific via/cell costs.

    .alpha 0.7
    .beta 1.1
    .gamma 1.0
    .delta 1.0
    .v            // via cost
    10
    .l            // layer 1 cell costs
    10 13 8 9 ...

### 4. Output Routing Log (`.lg`)
Outputs the real positions of the lower-left corner of the start/end GCells.

    n1
    via
    M2 65 150 355 150
    via                 
    M1 355 150 355 210
    .end
    n2
    ...

---

## 🔗 References & Acknowledgement
* **Course Assignment**: The test cases and design constraints used in this project were provided by the **Pysical Design Automation (PDA)** course team at **National Yang Ming Chiao Tung University (NYCU)**.
* **Algorithm Basis**: Pathfinding logic is heavily based on A* Search Principles and heuristics used in VLSI Physical Design.

---

## ⚠️ License & Academic Integrity

This project is released for **educational and portfolio purposes only**.

* **Copyright**: The implementation code is © 2026 Bo-An Li. All rights reserved.
* **Course Material**: The problem statement, input constraints, and test cases belong to the course administration.
* **Warning**: If you are a student currently taking this course or a similar CAD/EDA course, **do not copy or plagiarize this code**. Academic dishonesty may lead to severe consequences.
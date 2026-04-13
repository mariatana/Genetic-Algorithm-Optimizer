# Optimizator de Funcții prin Algoritmi Genetici (C++)

Acest proiect reprezintă o implementare de la zero a unui **Algoritm Genetic** în C++, având ca scop găsirea punctului de maxim pentru o funcție polinomială de gradul 2 (ex: `f(x) = -x^2 + x + 2`) pe un domeniu dat.

Proiectul a fost dezvoltat ca o aplicație educațională pentru a demonstra mecanismele biologice ale evoluției aplicate în optimizarea matematică.

## 🧬 Caracteristici Implementate

* **Codificare Binară:** Cromozomii sunt reprezentați ca șiruri de biți (`std::vector<bool>`). Lungimea cromozomului este calculată dinamic în funcție de interval și de precizia cerută (ex: 6 zecimale).
* **Selecție tip Ruletă (Roulette Wheel):** Extragerea se face pe baza probabilităților cumulate, folosind **căutarea binară** pentru eficiență maximă.
* **Elitism:** Cel mai bun individ din generația curentă este trecut automat în generația următoare pentru a preveni pierderea soluției optime.
* **Încrucișare (Crossover):** Încrucișare cu un singur punct de tăietură (Single-point crossover) generat aleator.
* **Mutație:** Mutație rară (bit-flip) aplicată independent pe fiecare genă pentru a menține diversitatea populației.

## 💻 Tehnologii Folosite
* **Limbaj:** C++ (Standard C++11 sau mai nou)
* **Biblioteci:** `<iostream>`, `<vector>`, `<cmath>`, `<random>` (pentru generare stocastică de înaltă calitate, folosind `Mersenne Twister`).

// =====================================================================
// Suite unitaria de DynamicArray.
//
// Compilacion:
//   cmake -S . -B build -DMULTIVERSO_TESTS=ON
//   cmake --build build
//   ctest --test-dir build --output-on-failure -L unit
//
// =====================================================================
#include <catch2/catch_test_macros.hpp>

#include "core/DynamicArray.hpp"

TEST_CASE("DynamicArray por defecto esta vacio", "[unit][dynamic_array]") {
    DynamicArray<int> arr;
    REQUIRE(arr.empty());
    REQUIRE(arr.size() == 0);
    REQUIRE(arr.capacity() == 0);
    REQUIRE(arr.full());
}

TEST_CASE("DynamicArray con capacidad inicial", "[unit][dynamic_array]") {
    DynamicArray<int> arr(10);
    REQUIRE(arr.empty());
    REQUIRE(arr.size() == 0);
    REQUIRE(arr.capacity() == 10);
    REQUIRE_FALSE(arr.full());
}

TEST_CASE("DynamicArray con lista de inicializacion", "[unit][dynamic_array]") {
    DynamicArray<int> arr = {1, 2, 3, 4, 5};
    REQUIRE_FALSE(arr.empty());
    REQUIRE(arr.size() == 5);
    REQUIRE(arr.capacity() == 5);
    REQUIRE(arr.full());
    REQUIRE(arr[0] == 1);
    REQUIRE(arr[4] == 5);
}

TEST_CASE("DynamicArray push_back y pop_back", "[unit][dynamic_array]") {
    DynamicArray<int> arr;
    
    arr.push_back(10);
    arr.push_back(20);
    arr.push_back(30);
    
    REQUIRE(arr.size() == 3);
    REQUIRE(arr[0] == 10);
    REQUIRE(arr[1] == 20);
    REQUIRE(arr[2] == 30);
    
    int val = arr.pop_back();
    REQUIRE(val == 30);
    REQUIRE(arr.size() == 2);
    
    val = arr.pop_back();
    REQUIRE(val == 20);
    REQUIRE(arr.size() == 1);
}

TEST_CASE("DynamicArray clear", "[unit][dynamic_array]") {
    DynamicArray<int> arr = {1, 2, 3};
    REQUIRE_FALSE(arr.empty());
    
    arr.clear();
    REQUIRE(arr.empty());
    REQUIRE(arr.size() == 0);
}

TEST_CASE("DynamicArray front y back", "[unit][dynamic_array]") {
    DynamicArray<int> arr = {10, 20, 30};
    REQUIRE(arr.front() == 10);
    REQUIRE(arr.back() == 30);
    
    arr.front() = 100;
    REQUIRE(arr[0] == 100);
}

TEST_CASE("DynamicArray reserve y shrink_to_fit", "[unit][dynamic_array]") {
    DynamicArray<int> arr;
    arr.push_back(1);
    arr.push_back(2);
    
    uint32_t capInicial = arr.capacity();
    REQUIRE(capInicial == 4);
    
    arr.reserve(10);
    REQUIRE(arr.capacity() == 10);
    REQUIRE(arr.size() == 2);
    
    arr.shrink_to_fit();
    REQUIRE(arr.capacity() == 2);
    REQUIRE(arr.size() == 2);
}

TEST_CASE("DynamicArray copia profunda", "[unit][dynamic_array]") {
    DynamicArray<int> original = {1, 2, 3};
    DynamicArray<int> copia(original);
    
    REQUIRE(copia.size() == original.size());
    REQUIRE(copia.capacity() == original.capacity());
    REQUIRE(copia[0] == 1);
    REQUIRE(copia[2] == 3);
    
    copia[0] = 999;
    REQUIRE(original[0] == 1);
}

TEST_CASE("DynamicArray asignacion por copia", "[unit][dynamic_array]") {
    DynamicArray<int> arr1 = {1, 2, 3};
    DynamicArray<int> arr2;
    
    arr2 = arr1;
    REQUIRE(arr2.size() == 3);
    REQUIRE(arr2[0] == 1);
    REQUIRE(arr2[2] == 3);
}

TEST_CASE("DynamicArray movimiento", "[unit][dynamic_array]") {
    DynamicArray<int> original = {1, 2, 3};
    uint32_t capOriginal = original.capacity();
    
    DynamicArray<int> movido(std::move(original));
    REQUIRE(movido.size() == 3);
    REQUIRE(movido.capacity() == capOriginal);
    REQUIRE(movido[0] == 1);
    REQUIRE(movido[2] == 3);
    
    REQUIRE(original.empty());
    REQUIRE(original.capacity() == 0);
}

TEST_CASE("DynamicArray asignacion por movimiento", "[unit][dynamic_array]") {
    DynamicArray<int> original = {1, 2, 3};
    DynamicArray<int> destino;
    
    destino = std::move(original);
    REQUIRE(destino.size() == 3);
    REQUIRE(destino[0] == 1);
    
    REQUIRE(original.empty());
}

TEST_CASE("DynamicArray acceso fuera de rango lanza excepcion", "[unit][dynamic_array]") {
    DynamicArray<int> arr = {1, 2, 3};
    
    REQUIRE_THROWS_AS(arr[5], std::out_of_range);
    REQUIRE_THROWS_AS(arr[10], std::out_of_range);
}

TEST_CASE("DynamicArray pop_back en vacio lanza excepcion", "[unit][dynamic_array]") {
    DynamicArray<int> arr;
    REQUIRE_THROWS_AS(arr.pop_back(), std::out_of_range);
}

TEST_CASE("DynamicArray front/back en vacio lanza excepcion", "[unit][dynamic_array]") {
    DynamicArray<int> arr;
    REQUIRE_THROWS_AS(arr.front(), std::out_of_range);
    REQUIRE_THROWS_AS(arr.back(), std::out_of_range);
}

TEST_CASE("DynamicArray data() y iteradores", "[unit][dynamic_array]") {
    DynamicArray<int> arr = {10, 20, 30};
    
    int* data = arr.data();
    REQUIRE(data != nullptr);
    REQUIRE(data[0] == 10);
    REQUIRE(data[2] == 30);
    
    int sum = 0;
    for (auto it = arr.begin(); it != arr.end(); ++it) {
        sum += *it;
    }
    REQUIRE(sum == 60);
    
    sum = 0;
    for (int val : arr) {
        sum += val;
    }
    REQUIRE(sum == 60);
}

TEST_CASE("DynamicArray crecimiento automatico", "[unit][dynamic_array]") {
    DynamicArray<int> arr;
    REQUIRE(arr.capacity() == 0);
    
    arr.push_back(1);
    REQUIRE(arr.capacity() == 4);
    
    for (int i = 2; i <= 4; ++i) {
        arr.push_back(i);
    }
    REQUIRE(arr.full());
    
    arr.push_back(5);
    REQUIRE(arr.capacity() == 8);
    REQUIRE(arr.size() == 5);
}

TEST_CASE("DynamicArray con tipos personalizados", "[unit][dynamic_array]") {
    struct Point {
        int x, y;
        bool operator==(const Point& other) const { return x == other.x && y == other.y; }
    };
    
    DynamicArray<Point> arr;
    arr.push_back(Point{1, 2});
    arr.push_back(Point{3, 4});
    
    REQUIRE(arr.size() == 2);
    REQUIRE(arr[0].x == 1);
    REQUIRE(arr[0].y == 2);
    REQUIRE(arr[1].x == 3);
    REQUIRE(arr[1].y == 4);
}
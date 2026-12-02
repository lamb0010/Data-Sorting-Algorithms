#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "implot.h"
#include "GLFW/glfw3.h"

#include <iostream>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <random>
#include <algorithm>
#include <cstdio>



using namespace std;
using namespace std::chrono;

constexpr int MAX_ELEMENT = 1000000; // max elements
constexpr int max_run = 50; //maximum runtime

//BS
void bubbleSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]);
                swapped = true;
            }
        }
        if (!swapped)break;
    }
}

//IS
void insertionSort(int a[], int n) {
    for (int i = 1; i < n; i++) {
        int temp = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > temp) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = temp;
    }
}

//MS.M
void merge(int a[], int m, int l, int r) {
    int mid = m - l + 1;
    int nid = r - m;
    auto *L = new int [mid];
    auto *R = new int [nid];

    for (int i = 0; i < mid; i++) {
        L[i] = a[l + i];
    }
    for (int j = 0; j < nid; j++) {
        R[j] = a[m + j + 1];
    }
    int i = 0, j = 0, k = l;
    while (i < mid && j < nid) {
        if (L[i] <= R[j]) {
            a[k] = L[i];
            i++;
        }else {
            a[k] = R[j];
            j++;
        }
        k++;
    }
    while (i < mid) {
            a[k] = L[i];
            i++;
            k++;
        }
    while (j < nid) {
        a[k] = R[j];
        j++;
        k++;
    }
    delete[] R;
    delete[] L;
}

//MS
void mergeSort(int a[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;

        mergeSort(a, l, m);
        mergeSort(a, m + 1, r);

        merge(a, m, l, r);
    }
}

//PrintArray
void printArray(int a[], int n) {
    for (int i = 0; i < n; i++) {
        cout << a[i];
        if (i<n-1) cout << ",";
    }
    cout << endl;
}

//QSP
int partition(int a[], int l, int r) {
    int pivot = a[l];
    int i = l - 1;
    int j = r + 1;

    while (true) {
        do i++; while (a[i] < pivot);
        do j--; while (a[j] > pivot);
        if (i>=j) return j;
        swap(a[i], a[j]);
    }
}

//QS
void quickSort(int a[], int l, int r) {
    if (l<r) {
        int p = partition(a, l, r);
        quickSort(a, l, p);
        quickSort(a, p+1, r);
    }

}

//HSH
void heapify(int a[], int n, int i) {
    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;

    if (l<n && a[l] > a[i]) {
        largest = l;
    }
    if (r<n && a[r] > a[largest]) {
        largest = r;
    }
    if (largest != i) {
        swap(a[i], a[largest]);
        heapify(a, n, largest);
    }
}

//HS
void heapSort(int a[], int n) {
    for (int i = n/2 - 1; i >= 0; i--) {
        heapify(a, n, i);
    }
    for (int i = n-1; i > 0; i--) {
        swap(a[0], a[i]);
        heapify(a, i, 0);
    }
}

//GS.SS
void shellSort(int a[], int n) {
    for (int gap = n / 2; gap > 0; gap = gap / 2) {
        for (int i = gap; i < n; i++) {
            int temp = a[i];
            int j;
            for (j = i; j >=gap && a[j-gap] > temp; j -= gap) {
                a[j] = a[j-gap];
            }
            a[j]=temp;
        }
    }
}

//Number Generator
int randBetween() {
    const int minvalue = -10000;
    const int maxvalue = 10000;
    static std::mt19937 prng(random_device{}());
    std::uniform_int_distribution<int> dist(minvalue, maxvalue);
    return dist(prng);
}

//Benchmark Structure
struct BenchmarkState {
    int n = 50; //Default Value
    bool print_to_console = false;
    const char* labels[6] = {"INSERTION", "BUBBLE", "MERGE", "QUICK", "HEAP", "SHELL"}; //Names for the bar charts

    double latest_ns[6] = {0.0};
    double latest_ms[6] = {0.0};
    double latest_us[6] = {0.0};

    int history_count = 0; //Amount of runtime
    double history_n[max_run] = {0.0};
    double history_us[6][max_run] = {{0.0}};
};

//Call.BenchMark
void RunBenchmark(BenchmarkState& state) {
    int n = state.n;
    int* b = new int[n];
    int* a = new int[n];

    for (int i = 0; i < n; i++) {
        b[i] = randBetween();
    }
    // IS.TIME
    copy(b,b+n,a);
    auto start = chrono::high_resolution_clock::now();
    insertionSort(a, n);
    auto end = chrono::high_resolution_clock::now();
    auto duration_ns = duration_cast<chrono::nanoseconds>(end - start).count();
    double duration_us = duration_ns /1000.0;
    if (duration_us < 0.001) duration_us = 0.001;
    double duration_ms = duration_ns /1000000.0;
    state.latest_ns[0] = (double)duration_ns;
    state.latest_us[0] = duration_us;
    state.latest_ms[0] = duration_ms;
    if (state.print_to_console) {
        cout<<"\n(INSERTION)Sorted Array : "<<endl;
        printArray(a,n);
        cout<<"Process Time : "<<fixed<<setprecision(2)<<duration_ns<<" ns. "<<duration_us<<" us. "<<duration_ms<<" ms. "<<endl;
    }

    //BS.TIME
    copy(b,b+n,a);
    start = chrono::high_resolution_clock::now();
    bubbleSort(a, n);
    end = chrono::high_resolution_clock::now();
    duration_ns = duration_cast<chrono::nanoseconds>(end - start).count();
    duration_us = duration_ns /1000.0;
    if (duration_us < 0.001) duration_us = 0.001;
    duration_ms = duration_ns /1000000.0;
    state.latest_ns[1] = (double)duration_ns;
    state.latest_us[1] = duration_us;
    state.latest_ms[1] = duration_ms;
    if (state.print_to_console) {
        cout<<"\n(BUBBLE)Sorted Array : "<<endl;
        printArray(a,n);
        cout<<"Process Time : "<<fixed<<setprecision(2)<<duration_ns<<" ns. "<<duration_us<<" us. "<<duration_ms<<" ms. "<<endl;
    }

    //MS.TIME
    copy(b,b+n,a);
    start = chrono::high_resolution_clock::now();
    mergeSort(a, 0, n - 1);
    end = chrono::high_resolution_clock::now();
    duration_ns = duration_cast<chrono::nanoseconds>(end - start).count();
    duration_us = duration_ns /1000.0;
    if (duration_us < 0.001) duration_us = 0.001;
    duration_ms = duration_ns /1000000.0;
    state.latest_ns[2] = (double)duration_ns;
    state.latest_us[2] = duration_us;
    state.latest_ms[2] = duration_ms;
    if (state.print_to_console) {
        cout<<"\n(MERGE)Sorted Array : "<<endl;
        printArray(a,n);
        cout<<"Process Time : "<<fixed<<setprecision(2)<<duration_ns<<" ns. "<<duration_us<<" us. "<<duration_ms<<" ms. "<<endl;
    }
    //QS.TIME
    copy(b,b+n,a);
    start = chrono::high_resolution_clock::now();
    quickSort(a, 0, n - 1);
    end = chrono::high_resolution_clock::now();
    duration_ns = duration_cast<chrono::nanoseconds>(end - start).count();
    duration_us = duration_ns /1000.0;
    if (duration_us < 0.001) duration_us = 0.001;
    duration_ms = duration_ns /1000000.0;
    state.latest_ns[3] = (double)duration_ns;
    state.latest_us[3] = duration_us;
    state.latest_ms[3] = duration_ms;
    if (state.print_to_console) {
        cout<<"\n(QUICK)Sorted Array : "<<endl;
        printArray(a,n);
        cout<<"Process Time : "<<fixed<<setprecision(2)<<duration_ns<<" ns. "<<duration_us<<" us. "<<duration_ms<<" ms. "<<endl;
    }

    //HS.TIME
    copy(b,b+n,a);
    start = chrono::high_resolution_clock::now();
    heapSort(a,n);
    end = chrono::high_resolution_clock::now();
    duration_ns = duration_cast<chrono::nanoseconds>(end - start).count();
    duration_us = duration_ns /1000.0;
    if (duration_us < 0.001) duration_us = 0.001;
    duration_ms = duration_ns /1000000.0;
    state.latest_ns[4] = (double)duration_ns;
    state.latest_us[4] = duration_us;
    state.latest_ms[4] = duration_ms;
    if (state.print_to_console) {
        cout<<"\n(HEAP)Sorted Array : "<<endl;
        printArray(a,n);
        cout<<"Process Time : "<<fixed<<setprecision(2)<<duration_ns<<" ns. "<<duration_us<<" us. "<<duration_ms<<" ms. "<<endl;
    }

    //SS.TIME
    copy(b,b+n,a);
    start = chrono::high_resolution_clock::now();
    shellSort(a,n);
    end = chrono::high_resolution_clock::now();
    duration_ns = duration_cast<chrono::nanoseconds>(end - start).count();
    duration_us = duration_ns /1000.0;
    if (duration_us < 0.001) duration_us = 0.001;
    duration_ms = duration_ns /1000000.0;
    state.latest_ns[5] = (double)duration_ns;
    state.latest_us[5] = duration_us;
    state.latest_ms[5] = duration_ms;
    if (state.print_to_console) {
        cout<<"\n(SHELL)Sorted Array : "<<endl;
        printArray(a,n);
        cout<<"Process Time : "<<fixed<<setprecision(2)<<duration_ns<<" ns. "<<duration_us<<" us. "<<duration_ms<<" ms. "<<endl;
    }

    if (state.history_count < max_run) {
        int idx = state.history_count++;
        state.history_n[idx] = (double)n;
        for (int i = 0; i < 6; i++) {
            state.history_us[i][idx] = state.latest_us[i];
        }
    }
    delete[] b;
    delete[] a;
}

//OpenGL.GLFW3.ImGUI.ImPlot
int main(){
    if (!glfwInit()) {
        cout<<"GLFW FAILED TO LAUNCH - LINE 330";
        return 1;
    }

    const char *glsl_version = "#version 330 core\n";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    //Create Window
    GLFWwindow *window = glfwCreateWindow(1280,960, "Algorithm Sorting Benchmark 1 (Fixed Parameter)", nullptr, nullptr);
    if (!window) {
        cout<<"GLFW WINDOW FAILED TO LAUNCH - LINE 339";
        return 1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); //VSync *very cool

    IMGUI_CHECKVERSION(); //Check version
    ImGui::CreateContext();
    ImPlot::CreateContext();
    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    BenchmarkState state;
    bool use_log_scale = true;
    bool enable_zoom = false;
    bool light_mode = false;

    RunBenchmark(state); // Note : state.history_us and state.latest_us both record time, but history belong to 2D array to work with state.history.n

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::SetNextWindowPos(ImVec2(0,0));
        ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
        ImGui::Begin("Sorting Benchmark", nullptr, ImGuiWindowFlags_NoSavedSettings);

        ImGui::SetNextItemWidth(150); // TextBox Limit
        ImGui::InputInt("Element (N)", &state.n, 100, 500);
        if (state.n<4) state.n=4;
        if (state.n > MAX_ELEMENT) state.n= MAX_ELEMENT;

        ImGui::SameLine();
        if (ImGui::Button("Run Benchmark", ImVec2(100, 20))) {
            RunBenchmark(state);
        }
        ImGui::SameLine(); //Sort All Size
        if (ImGui::Button("Sweep(All Sizes)")) {
            const int sizes[9] = {10,25,50,100,250,500,2500,5000,10000};
            for (int i = 0; i < 9; i++) {
                state.n = sizes[i];
                RunBenchmark(state);
            }
        }
        ImGui::SameLine(); //Wipe History
        if (ImGui::Button("Clear History")) {
            state.history_count = 0;
        }
        ImGui::SameLine();// Exportation
        if (ImGui::Button("Export Data (CSV)")) {
            ofstream file("result.csv");
            if (file.is_open()) {
                file<<"(Microsecond : us)\n"<<"Insertion-Sort, Bubble-Sort, Merge-Sort, Quick-Sort, Heap-Sort, Shell-Sort\n";
                for (int j = 0; j < state.history_count; j++) {
                    file<<fixed<<setprecision(0)<<state.history_n[j]<<" Data"<<"\n";
                    for (int i = 0; i < 6; i++) {
                        file<<fixed<<setprecision(3)<<state.history_us[i][j]<<" , ";
                    }
                    file<<"us\n";
                }
                file.close();
                cout<<"Saved result.csv"<<endl;
            }
        }

        ImGui::SameLine();
        ImGui::Checkbox("Use Log Scale", &use_log_scale);

        ImGui::SameLine();
        ImGui::Checkbox("Enable Zoom", &enable_zoom);

        ImGui::SameLine();
        ImGui::Checkbox("Flashbang", &light_mode);


        ImGui::Separator();

        char bar_title[50];
        snprintf(bar_title, sizeof(bar_title), "Sorting %d Data", state.n);
        double positions[6] = {0.0, 1.0, 2.0, 3.0, 4.0, 5.0};

        if (light_mode) { // Light Mode "Highly NOT recommended"
            ImGui::StyleColorsLight();
        }else {
            ImGui::StyleColorsDark();
        }

        if (ImPlot::BeginPlot(bar_title, ImVec2(-1,300))) {

            ImPlot::SetupAxes("Algorithms", "Time(us)",ImPlotAxisFlags_AutoFit, ImPlotAxisFlags_AutoFit);
            if (use_log_scale) ImPlot::SetupAxisScale(ImAxis_Y1, ImPlotScale_Log10);
            ImPlot::SetupAxisTicks(ImAxis_X1, positions, 6,state.labels);
            ImVec4 bar_colours[6] = {
                ImVec4(0.84f, 1.50f, 0.61f, 1.0f),
                ImVec4(0.62f, 0.63f, 0.91f, 1.0f),
                ImVec4(1.00f, 0.53f, 0.00f, 1.0f),
                ImVec4(1.00f, 0.00f, 0.19f, 1.0f),
                ImVec4(0.96f, 0.15f, 0.56f, 1.0f),
                ImVec4(1.00f, 0.94f, 0.00f, 1.0f),
            };
            for (int i = 0; i < 6; i++) {
                ImPlotSpec spec;
                spec.FillColor = bar_colours[i];
                spec.LineColor = bar_colours[i];
                ImPlot::PlotBars(state.labels[i], &positions[i], &state.latest_us[i] ,1, 0.5, spec);
            }

            ImPlot::EndPlot();
        }
        if (ImPlot::BeginPlot("Scaling", ImVec2(-1,380))) {
            if (enable_zoom) {
                ImPlot::SetupAxes("Element(N)", "Time(us)");
            }else {
                ImPlot::SetupAxes("Element(N)", "Time(us)", ImPlotAxisFlags_AutoFit, ImPlotAxisFlags_AutoFit);
            }
            if (use_log_scale)ImPlot::SetupAxisScale(ImAxis_Y1, ImPlotScale_Log10);
            ImPlot::SetupLegend(ImPlotLocation_NorthWest);

            if (state.history_count>0) {
                ImVec4 alg_colours[6] = {
                    ImVec4(0.84f, 1.50f, 0.61f, 1.0f),
                    ImVec4(0.62f, 0.63f, 0.91f, 1.0f),
                    ImVec4(1.00f, 0.53f, 0.00f, 1.0f),
                    ImVec4(1.00f, 0.00f, 0.19f, 1.0f),
                    ImVec4(0.96f, 0.15f, 0.56f, 1.0f),
                    ImVec4(1.00f, 0.94f, 0.00f, 1.0f),
                };
                ImPlotSpec spec;
                spec.Marker = ImPlotMarker_Square;
                for (int i = 0; i < 6; i++) {
                    spec.FillColor = alg_colours[i];
                    spec.LineColor = alg_colours[i];
                    ImPlot::PlotLine(state.labels[i], state.history_n, state.history_us[i], state.history_count,spec);
                }
                }
            ImPlot::EndPlot();
            }
        if (ImGui::BeginTable("Result Table", 4 , ImGuiTableFlags_Borders | ImGuiTableFlags_Resizable)) {
            ImGui::TableSetupColumn("Algorithm");
            ImGui::TableSetupColumn("Nanoseconds");
            ImGui::TableSetupColumn("Microseconds");
            ImGui::TableSetupColumn("Milliseconds");
            ImGui::TableHeadersRow();

            for (int i = 0; i < 6; i++) {
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0); ImGui::Text("%s", state.labels[i]);
                ImGui::TableSetColumnIndex(1); ImGui::Text("%.2f ns", state.latest_ns[i]);
                ImGui::TableSetColumnIndex(2); ImGui::Text("%.2f us", state.latest_us[i]);
                ImGui::TableSetColumnIndex(3); ImGui::Text("%.2f ms", state.latest_ms[i]);
            }
            ImGui::EndTable();
        }

        ImGui::End();

        ImGui::Render();
        int display_w, display_h;
        glfwGetWindowSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.1f, 0.1f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);

    }
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImPlot::DestroyContext();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;

}

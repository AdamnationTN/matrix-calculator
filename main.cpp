#include <iostream>
#include "Matrix.h"
#include <string>
#include "Vector.h"
#include "imgui/imgui.h"
#include "imgui/backends/imgui_impl_opengl3.h"
#include "imgui/backends/imgui_impl_glfw.h"
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <bitset>
#include "precision.h"
const int WIDTH = 1600;

const int HEIGHT = 900;

enum class MatrixErrors{
    DIMENSTION_ERROR = 0,
    MULTIPLICATION_DIMENSTIONS = 1,
    SINGULAR = 2,    
    COUNT
};


constexpr size_t ToIndex(MatrixErrors err){
    return static_cast<size_t>(err);
}
#include "StatusMessage.h"

static void glfw_error_callback(int error, const char *desc)
{
    fprintf(stderr, "GLFW Error %d: %s\n", error, desc);
}

static inline void TextCentered(const char* text) {
    float availWidth = ImGui::GetContentRegionAvail().x;
    float textWidth  = ImGui::CalcTextSize(text).x;

    // Only indent if the text actually fits inside the available space
    if (textWidth < availWidth) {
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (availWidth - textWidth) * 0.5f);
    }
    ImGui::TextUnformatted(text);
}


int main()
{
    StatusMessage status;
    /*
    auto setOnlyError = [&](MatrixErrors err) {
        flags.reset();
        flags.set(ToIndex(err));
    };
    */
    glfwSetErrorCallback(glfw_error_callback);
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }
    IMGUI_CHECKVERSION();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    GLFWwindow *window = glfwCreateWindow(WIDTH, HEIGHT, "Matrix calculator", nullptr, nullptr);
    if (window == nullptr)
    {
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui::StyleColorsClassic();
    
    ImFont *font = io.Fonts->AddFontFromFileTTF("imgui/misc/fonts/Roboto-Medium.ttf", 15.0f);
    
    ImFont *boldfont = io.Fonts->AddFontFromFileTTF("fontstest/Roboto-Bold.ttf",15.0f);
    if (font == nullptr)
    {
        std::cerr << "failed to load ttf font ,back to the default";
        io.Fonts->AddFontDefault();
    }
    if (boldfont == nullptr){
        std::cerr << "failed to load ttf font ,back to the default";
        io.Fonts->AddFontDefault();
    }
    ImGui_ImplOpenGL3_Init("#version 330");
    static bool showCloseButton = false;
    static bool showDemoWindow = true;
    ImVec4 clear_color = ImVec4(0.06f, 0.06f, 0.06f, 1);
    static bool bselected = true;
    //dimentions
    static int Row = 3, col = 3;
    static int rowb = 2, colb = 2;
    static int rowRes = 2, colRes = 2;
    
    // Matrices ready for operations    
    static Matrix<double> matA(Row, col);
    static Matrix<double> matB(rowb, colb);
    static Matrix<double> matRes(rowRes,colRes);
    static double detA = 0;
    static double detB = 0;
    ImVec4 red_error_flag_color = ImVec4(1.0f,0.3f,0.3f,1.0f);
    while (!glfwWindowShouldClose(window))
    {
        glfwWaitEventsTimeout(0.25);
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
        ImGui::Begin("Matrix Calculator", &showCloseButton, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_MenuBar);
        // Menu Bar (file,About etc)
        if (ImGui::BeginMenuBar()){
            if (ImGui::BeginMenu("File")){
                
                ImGui::EndMenu();
                }
            if (ImGui::BeginMenu("About")){
                ImGui::BeginChild("AboutID",ImVec2{640,480},ImGuiChildFlags_Borders, ImGuiWindowFlags_NoCollapse);
                    ImGui::PushFont(boldfont);
                    TextCentered("Matrix Calculator 1.0v");
                    ImGui::PopFont();
                ImGui::EndChild();
                ImGui::EndMenu();
            }
                ImGui::EndMenuBar();
        }
       //Mat A
       ImGui::SeparatorText("MatA");
       //buttons related to MatA
       if (ImGui::Button("2x2A"))
       {
            Row = 2;
            col = 2;
            matA.resize(2, 2);
        }
        ImGui::SameLine();
        if (ImGui::Button("3x3A"))
        {
            Row = 3;
            col = 3;
            matA.resize(3, 3);
        }
        ImGui::SameLine();
        if (ImGui::Button("4x4A"))
        {
            Row = 4;
            col = 4;
            matA.resize(4, 4);
        }
        ImGui::SameLine();
        if (ImGui::Button("det(A)")){
            detA = matA.Determinant();
        }
        ImGui::SameLine();
        if (ImGui::Button("Inv(A)")){
            try{
                matRes = matA.Inverse();
                rowRes = matRes.getRow();
                colRes = matRes.getCols();
            }
            catch(const std::exception& e){
                status.setError(MatrixErrors::SINGULAR,e.what());
                // setOnlyError(MatrixErrors::SINGULAR);
            }
        }
        //Determinant Indicator
        ImGui::Text("det(A) = %lf",detA);
        
        std::string tableID = "MatA_" + std::to_string(Row) + "x" + std::to_string(col);
        // Initializing MatA
        
        if (ImGui::BeginTable(tableID.c_str(), col,ImGuiTableFlags_SizingFixedSame))
        {
            for (int r = 0; r < Row; r++)
            {
                //go to next row of matrix
                ImGui::TableNextRow();
                for (int c = 0; c < col; c++)
                {
                    //initilizing columns process
                    ImGui::TableSetColumnIndex(c);
                    ImGui::PushID(r * col + c);
                    ImGui::SetNextItemWidth(150.0f);
                    
                    
                    double step = 0.1;
                    //getting input from user
                    ImGui::InputScalar("##a", ImGuiDataType_Double, &matA[r][c], &step, nullptr, "%.2f");

                    ImGui::PopID();
                }
            }
            ImGui::EndTable();
        }
        //Mat B
        //repeat the same process
        ImGui::SeparatorText("MatB");
        //Buttons for Sizing matrix
        //Buttons related to MatB
        if (ImGui::Button("2x2B"))
        {
            rowb = 2;
            colb = 2;
            matB.resize(2, 2);
        }
        ImGui::SameLine();
        if (ImGui::Button("3x3B"))
        {
            rowb = 3;
            colb = 3;
            matB.resize(3, 3);
        }
        ImGui::SameLine();
        if (ImGui::Button("4x4B"))
        {
            rowb = 4;
            colb = 4;
            matB.resize(4, 4);
        }
        ImGui::SameLine();
        if (ImGui::Button("det(B)")){
            detB = matB.Determinant();
        }
        ImGui::SameLine();
        if (ImGui::Button("Inv(B)")){
            try{matRes = matB.Inverse();
                rowRes = matRes.getRow();
                colRes = matRes.getCols();
            
            }
            catch(const std::exception& e){
                // setOnlyError(MatrixErrors::SINGULAR);
                status.setError(MatrixErrors::SINGULAR,e.what());
            }
        }
        //Determinant Indicator
        ImGui::Text("det(B) = %lf",detB);
        // Replace your table block with this
        std::string tableIDB = "MatB_" + std::to_string(rowb) + "x" + std::to_string(colb);
        if (ImGui::BeginTable(tableIDB.c_str(), colb,ImGuiTableFlags_SizingFixedFit))
        {
            for (int r = 0; r < rowb; r++)
            {
                ImGui::TableNextRow();
                for (int c = 0; c < colb; c++)
                {
                    ImGui::TableSetColumnIndex(c);
                    ImGui::PushID(r * colb + c);
                    ImGui::SetNextItemWidth(150.0f);
                    // Edits double directly in matA (change matA(r, c) to matA[r][c] if your class uses brackets)
                    double step = 0.5;
                    ImGui::InputScalar("##b", ImGuiDataType_Double, &matB[r][c], &step, nullptr, "%.2f");
                    ImGui::PopID();
                }
            }
            ImGui::EndTable();
        }
        
        if (ImGui::Button("A+B")){
            try {
                matRes = matA + matB;
                rowRes = Row;
                colRes = col;
            }
            catch(const std::exception& e){
                // setOnlyError(MatrixErrors::DIMENSTION_ERROR);
                status.setError(MatrixErrors::DIMENSTION_ERROR,e.what());
            }
            
        }
        ImGui::SameLine();
        if (ImGui::Button("A*B")){
            
            try{
                matRes = matA * matB;
                rowRes = matA.getRow();
                colRes = matB.getCols();
            }
            catch(const std::exception& e){
                // setOnlyError(MatrixErrors::MULTIPLICATION_DIMENSTIONS);
                status.setError(MatrixErrors::MULTIPLICATION_DIMENSTIONS,e.what());
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("A-B")){
            try{
                matRes = matA-matB;
                rowRes = Row;
                colRes = col;
            }
            catch(const std::exception& e){
                // setOnlyError(MatrixErrors::DIMENSTION_ERROR);
                status.setError(MatrixErrors::DIMENSTION_ERROR,e.what());

            }
        }
        status.Draw();
        std::string tableIDRes = "MatRes_" + std::to_string(rowRes) + "x" + std::to_string(colRes);
        if (ImGui::BeginTable(tableIDRes.c_str(), colRes,ImGuiTableFlags_SizingFixedFit))
        {
                for (int r = 0; r < rowRes; r++)
                {
                    ImGui::TableNextRow();
                    for (int c = 0; c < colRes; c++)
                    {
                        ImGui::TableSetColumnIndex(c);
                        ImGui::PushID(r * colRes + c);
                        ImGui::SetNextItemWidth(150.0f);
                        // Edits double directly in matA (change matA(r, c) to matA[r][c] if your class uses brackets)
                        double step = 0.5;
                        ImGui::InputScalar("##b", ImGuiDataType_Double, &matRes[r][c], &step, nullptr, "%.2f",ImGuiInputTextFlags_ReadOnly);
                        ImGui::PopID();
                    }
                }
                ImGui::EndTable();
        }
        

        
        

        ImGui::End();

        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(clear_color.x * clear_color.w, clear_color.y * clear_color.w, clear_color.z * clear_color.w, clear_color.w);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }
    ImGui_ImplOpenGL3_Shutdown();

    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
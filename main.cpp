#include <iostream>
#include "Matrix.h"
#include <string>
#include "Vector.h"
#include "imgui/imgui.h"
#include "imgui/backends/imgui_impl_opengl3.h"
#include "imgui/backends/imgui_impl_glfw.h"
#include <GLFW/glfw3.h>
#include <stdio.h>
const int WIDTH = 1920;

const int HEIGHT = 1080;


static void glfw_error_callback(int error, const char* desc){
    fprintf(stderr,"GLFW Error %d: %s\n",error,desc);
}

int main()
{   
    glfwSetErrorCallback(glfw_error_callback);
    if (!glfwInit()){
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    IMGUI_CHECKVERSION();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);    

    GLFWwindow* window = glfwCreateWindow(WIDTH,HEIGHT,"Matrix calculator test",nullptr,nullptr);
    if (window==nullptr){
        glfwTerminate();
        
        return 1;}
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    ImGui_ImplGlfw_InitForOpenGL(window,true);
    ImGui::StyleColorsClassic();
    ImFont* font = io.Fonts->AddFontFromFileTTF("imgui/misc/fonts/ProggyClean.ttf",15.0f);
    
    if (font == nullptr){
        std::cerr << "failed to load ttf font ,back to the default";
        io.Fonts->AddFontDefault();
    }
    ImGui_ImplOpenGL3_Init("#version 330");
    static bool showCloseButton = false;
    static bool showDemoWindow = true;
    ImVec4 clear_color = ImVec4(0.06f,0.06f,0.06f,1);
    static bool bselected = true;

    static int Row = 3,col = 3;
    static int rowb = 2 , colb = 2;
    static Matrix<double> matA(Row,col);
    static Matrix<double> matB(rowb,colb);
    while (!glfwWindowShouldClose(window)){
        glfwPollEvents();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        ImGui::SetNextWindowPos(ImVec2(0,0));
        ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);



        ImGui::Begin("Matrix Calculator",&showCloseButton,ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);
        
        ImGui::SeparatorText("MatA");
        if (ImGui::Button("2x2A")){
            Row = 2;
            col = 2;
            matA.resize(2,2);
        }
        ImGui::SameLine();
        if (ImGui::Button("3x3A")){
            Row = 3;
            col = 3;
            matA.resize(3,3);
        }
        ImGui::SameLine();
        if (ImGui::Button("4x4A")){
            Row = 4;
            col = 4;
            matA.resize(4,4);
        }
        std::string tableID = "MatA_"+std::to_string(Row)+"x"+std::to_string(col);
        // Replace your table block with this:
        if (ImGui::BeginTable(tableID.c_str(), col, ImGuiTableFlags_Borders | ImGuiTableFlags_SizingFixedSame)) {
            for (int r = 0; r < Row; r++) {
                ImGui::TableNextRow();
                for (int c = 0; c < col; c++) {
                    ImGui::TableSetColumnIndex(c);
                    ImGui::PushID(r * col + c);
                    ImGui::SetNextItemWidth(180.0f);
                
                // Edits double directly in matA (change matA(r, c) to matA[r][c] if your class uses brackets)
                double step = 0.1;
                ImGui::InputScalar("##a", ImGuiDataType_Double, &matA[r][c], &step, nullptr, "%.2f");
            
                ImGui::PopID();
        }
    }
    ImGui::EndTable();
    
}
    ImGui::SeparatorText("MatB");
    if (ImGui::Button("2x2B")){
    rowb = 2;
    colb = 2;
    matB.resize(2,2);
}
    ImGui::SameLine();
    if (ImGui::Button("3x3B")){
        rowb = 3;
        colb = 3;
        matB.resize(3,3);
    }
    ImGui::SameLine();
    if (ImGui::Button("4x4B")){
        rowb = 4;
        colb = 4;
        matB.resize(4,4);
    }
        // Replace your table block with this:
        std::string tableIDB = "MatB_"+std::to_string(rowb)+"x"+std::to_string(colb);
        if (ImGui::BeginTable(tableIDB.c_str(), col, ImGuiTableFlags_Borders | ImGuiTableFlags_SizingFixedFit)) {
            for (int r = 0; r < rowb; r++) {
            ImGui::TableNextRow();
            for (int c = 0; c < colb; c++) {
                ImGui::TableSetColumnIndex(c);
                ImGui::PushID(r * colb + c);
                ImGui::SetNextItemWidth(150.0f);

                // Edits double directly in matA (change matA(r, c) to matA[r][c] if your class uses brackets)
                double step = 0.1;
                ImGui::InputScalar("##b", ImGuiDataType_Double, &matB[r][c], &step, nullptr, "%.2f");
            
                ImGui::PopID();
        }
    }
    ImGui::EndTable();
    }       
        
        ImGui::End();

        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window,&display_w,&display_h);
        glViewport(0,0,display_w,display_h);
        glClearColor(clear_color.x * clear_color.w , clear_color.y * clear_color.w , clear_color.z * clear_color.w , clear_color.w);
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
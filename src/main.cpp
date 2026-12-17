#include "aircraft_configuration.h"
#include "avialib.h"
#include "aircraft_sprite.h"
#include <cstddef>
#include <cstdio>
#include <glm/ext/matrix_float3x3.hpp>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <assert.h>
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>


/**
 * Normalized controls for the aircraft
 */ 
struct AircraftControls {
    std::vector<double> thr_setting;
    double ailerons_pos = 0.0;
    double stabilizer_pos = 0.0;
    double rudder_pos = 0.0;
};

int main(void){

    glfwInit();
    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* video_mode = glfwGetVideoMode(monitor);
    GLFWwindow *window = glfwCreateWindow(video_mode->width, video_mode->height, "Aviation Library Test Project", monitor, NULL);
    assert(window);
    glfwMakeContextCurrent(window);
    if(gladLoadGL(glfwGetProcAddress) == 0){
	std::fprintf(stderr, "Failed to start glad\n");
	return -1;
    }
    
    ImGuiContext *gui_context = ImGui::CreateContext();
    ImGui::SetCurrentContext(gui_context);
    ImGui_ImplGlfw_InitForOpenGL(window,true);
    ImGui_ImplOpenGL3_Init("#version 330");
    
    avialib::Aircraft aircraft(
	{
	    .position = {0,0,0},
	    .velocity = {0,0,0},
	    .acceleration = {0,0,0},
	    .axes = glm::dmat3(1.0),
	    .mass = 1000.,
	    .engines = { avialib::Engine(1000.0) }
	}
    );
    std::vector<double> thr_setting = {0.0f};
    double ailerons_pos = 0.0;
    double stabilizer_pos = 0.0;
    const double dt = 1.0 / 240.0;
    AircraftSprite aircraft_sprite;
    
    while(!glfwWindowShouldClose(window)){
	glfwPollEvents();
	
	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();
	
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glm::dvec3 pos = aircraft.position();
	glm::dvec3 vel = aircraft.velocity();
	glm::dvec3 acc = aircraft.acceleration();
	aircraft_sprite.draw(window, aircraft);

	ImGui::Begin("Data");
	ImGui::Text("Position: <%.2f m, %.2f m, %.2f m>", pos.x, pos.y, pos.z);
	ImGui::Text("Velocity: <%.2f m/s, %.2f m/s, %.2f m/s>", vel.x, vel.y, vel.z);
	ImGui::Text("Acceleration: <%.2f m/s2, %.2f m/s2, %.2f m/s2>", acc.x, acc.y, acc.z);
	ImGui::End();

	double min = 0.0, max = 1.0;
	ImGui::Begin("Power plant");
	for(std::size_t i = 0; i < thr_setting.size(); ++i)
	    ImGui::VSliderScalar("Throttle", ImVec2(40, 150), ImGuiDataType_Double, &thr_setting[i], &min, &max, "%.2f");
	ImGui::End();

	min = -1.0;
	ImGui::Begin("Surfaces");
ImGui::VSliderScalar("Vertical stabilizer", ImVec2(40, 150), ImGuiDataType_Double, &stabilizer_pos, &min, &max);
	ImGui::SliderScalar("Ailerons", ImGuiDataType_Double, &ailerons_pos, &min, &max);
	ImGui::End();

	//ImGui::Begin("Flight view");
	//ImDrawList *draw_list = ImGui::GetWindowDrawList();
	//ImVec2 origin = ImGui::GetCursorScreenPos();
	//ImVec2 plane {origin.x + static_cast<float>(pos.x), origin.y -  static_cast<float>(pos.y)};
	//draw_list->AddCircleFilled(plane, 5.0f, IM_COL32(255, 80, 80, 255));
	//ImGui::End();


	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

 	aircraft.set_throttle(thr_setting);
	update_dynamics(aircraft, dt);

	glFinish();

	glfwSwapBuffers(window);
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    
    return 0;
}



void set_full_screen()
{
    
}

qt_add_executable(	app
			
			Main.cpp
			QJuliaEngine.cpp
			QJuliaWindow.cpp
			QJuliaWorker.cpp
)

target_include_directories(app PRIVATE ${CMAKE_SOURCE_DIR})

target_sources(		app PRIVATE

			${CMAKE_CURRENT_SOURCE_DIR}/HexFrameData.hpp
			${CMAKE_CURRENT_SOURCE_DIR}/HexMovieFragment.hpp
			${CMAKE_CURRENT_SOURCE_DIR}/QJuliaEngine.hpp
			${CMAKE_CURRENT_SOURCE_DIR}/QJuliaWindow.hpp
			${CMAKE_CURRENT_SOURCE_DIR}/QJuliaWorker.hpp
			${CMAKE_CURRENT_SOURCE_DIR}/Utl.hpp
)

target_include_directories(app PRIVATE ${CMAKE_SOURCE_DIR})

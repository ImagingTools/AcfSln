project(ifileproc LANGUAGES CXX)


include(${ACFDIR}/Config/CMake/StaticConfig.cmake)

if(EMSCRIPTEN)
	get_target_property(IFILEPROC_SOURCES ${PROJECT_NAME} SOURCES)
	list(FILTER IFILEPROC_SOURCES EXCLUDE REGEX "/(moc_)?CExternalFileConverterComp\\.(h|cpp)$")
	set_property(TARGET ${PROJECT_NAME} PROPERTY SOURCES "${IFILEPROC_SOURCES}")
endif()

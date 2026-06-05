include(CTest)
include(FetchContent)

FetchContent_Declare(
	NQuadsRDF
	GIT_REPOSITORY https://github.com/WhiteGobo/NQuadsRDF.git
	#GIT_TAG 7f424c76698a0df4b500d30a5917eaa2e038e65a
	FIND_PACKAGE_ARGS
)
FetchContent_MakeAvailable(NQuadsRDF)

add_executable(BasicRDFComparator_testdriver
	testdriver.c
)

target_link_libraries(BasicRDFComparator_testdriver PRIVATE
	NQuadsRDF
	BasicRDFGraphComparator
)

set(basepath "${CMAKE_CURRENT_SOURCE_DIR}/data")
add_test(NAME BasicRDFComparator::test1 COMMAND BasicRDFComparator_testdriver
	"--premise" "${basepath}/data01-in.nq"
	"--conclusion" "${basepath}/data01-out.nq"
)

add_test(NAME BasicRDFComparator::test2 COMMAND BasicRDFComparator_testdriver
	"--premise" "${basepath}/data02-in.nq"
	"--conclusion" "${basepath}/data02-out.nq"
	"--output-is-subgraph"
)

add_test(NAME BasicRDFComparator::test3 COMMAND BasicRDFComparator_testdriver
	"--premise" "${basepath}/data03-in.nq"
	"--conclusion" "${basepath}/data03-out.nq"
	"--expect-failure"
)

add_test(NAME BasicRDFComparator::test4 COMMAND BasicRDFComparator_testdriver
	"--premise" "${basepath}/data04-in.nq"
	"--conclusion" "${basepath}/data04-out.nq"
	"--output-is-subgraph"
	"--expect-failure"
)

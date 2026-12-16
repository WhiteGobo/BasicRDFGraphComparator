include(FetchContent)

FetchContent_Declare(
	NQuadsRDF
	GIT_REPOSITORY https://github.com/WhiteGobo/NQuadsRDF.git
	#GIT_TAG 7f424c76698a0df4b500d30a5917eaa2e038e65a
	FIND_PACKAGE_ARGS
)
FetchContent_MakeAvailable(NQuadsRDF)


FetchContent_Declare(
	CIriHelper
	GIT_REPOSITORY https://github.com/WhiteGobo/CIriHelper.git
	FIND_PACKAGE_ARGS
)
FetchContent_MakeAvailable(CIriHelper)

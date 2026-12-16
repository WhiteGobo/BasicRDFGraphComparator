#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>

//#include <fcntl.h>
#include "BasicRDFGraphComparator.h"
#include <NQuadsRDF.h>
#include <string.h>
//#include "cwalk.h"

const char* premisefile = NULL;
const char* outputfile = NULL;
bool output_is_subgraph = false;
bool expect = true;

static int parse_args(int argc, char *argv[]);
TripleStream* get_graph(const char* filepath);


int main(int argc, char *argv[]){
	TripleStream *premise_graph, *output_graph;
	bool success;
	int err;
	int fd;
	err = parse_args(argc, argv);
	if (err != 0) {
		exit(EXIT_FAILURE);
	}
	premise_graph = get_graph(premisefile);
	if (premise_graph == NULL){
		fprintf(stderr, "Couldnt load premise\n");
		exit(EXIT_FAILURE);
	}
	output_graph = get_graph(outputfile);
	if (output_graph == NULL){
		free_TripleStream(premise_graph);
		fprintf(stderr, "Couldnt load output\n");
		exit(EXIT_FAILURE);
	}
	if (output_is_subgraph){
		success = BRDFGC_is_subgraph_to(output_graph, premise_graph);
	} else {
		success = compare_triples(premise_graph, output_graph);
	}
	free_TripleStream(premise_graph);
	free_TripleStream(output_graph);
	if (success && !expect){
		fprintf(stderr, "Expected failure but got success\n");
		exit(EXIT_FAILURE);
	} else if (!success && expect){
		fprintf(stderr, "Got failure\n");
		exit(EXIT_FAILURE);
	}
	exit(EXIT_SUCCESS);
}

TripleStream* get_graph(const char* filepath){
	int err;
	TripleStream* graph = new_TripleStream();
	err = nquads_parse_file(filepath,
			(TripleHandler*) append_TripleStream, graph);
	if(err != 0){
		fprintf(stderr, "ERROR get_graph. Failed to parse file %s\n", filepath);
		free_TripleStream(graph);
		return NULL;
	}
	return graph;
}

static struct option parse_options[] = {
	{"premise", required_argument, NULL, 'p'},
	{"conclusion", required_argument, NULL, 'o'},
	{"output-is-subgraph", no_argument, NULL, 'S'},
	{"expect-failure", no_argument, NULL, 'x'},
        {NULL, 0, NULL, 0}
};


static int parse_args(int argc, char *argv[]){
	int err = 0;
	int c = 0;
	int option_index;
	while(c != -1){
		c = getopt_long(argc, argv, "",
				parse_options, &option_index);
		switch(c){
			case -1: //end of arguments
				break;
			case 'p':
				fprintf(stderr, "premisefile: %s\n", optarg);
				premisefile = optarg;
				break;
			case 'o':
				fprintf(stderr, "outfile: %s\n", optarg);
				outputfile = optarg;
				break;
			case 'S':
				output_is_subgraph = true;
				break;
			case 'x':
				expect = false;
				break;
			default:
				fprintf(stderr, "unrecognized argument\n");
				err = 1;
				break;
		}
	}
	return err;
}

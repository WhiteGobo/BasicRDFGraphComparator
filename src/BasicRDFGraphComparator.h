/**
 * more or less generated with cbindgen on lib.rs
 */

#include <stdio.h>
#include <stdint.h>


#ifndef RDF_TERMTYPE_DEFINED
#define RDF_TERMTYPE_DEFINED
typedef enum {
        URI = 0,
        BNODE = 1,
        TYPEDLITERAL = 2,
        LANGLITERAL = 3
} TERMTYPE;
#endif

typedef struct tripleStream TripleStream;

TripleStream *new_TripleStream();

void free_TripleStream(TripleStream *stream);

/**
 * Append next triple. Dont reuse old and will generate new list if old is NULL.
 *
 * subject_type can only be HELPER_LIB_GRAPH_BNODE or HELPER_LIB_GRAPH_URI.
 *
 * Special behaviour depending on object_value:
 * 	for bnodes and uri the object_suffix, will be ignored.
 * 	for uri if object_suffix is NULL or "" it will be overriden with
 * 	xsd:string("http://www.w3.org/2001/XMLSchema#string")
 * 	for lang literal this will memory leak if object_suffix is NULL
 *
 * Memory leak for object_suffix = NULL
 * and object_type = HELPER_LIB_GRAPH_LANG_LITERAL
 */
int8_t append_TripleStream(const char *subject_value,
                         uint8_t subject_type,
                         const char *predicate_value,
                         const char *object_value,
                         const char *object_suffix,
                         uint8_t object_type,
                         const char *graph,
                         uint8_t graph_type,
			 TripleStream *stream);

/**
 * Check Isomorphims of the given rdf graphs.
 */
bool compare_triples(TripleStream *first, TripleStream *second);

/**
 * Check if rdf sub_graph is isomorph to a subgraph of rdf super_graph.
 */
bool BRDFGC_is_subgraph_to(TripleStream *sub_graph, TripleStream *super_graph);

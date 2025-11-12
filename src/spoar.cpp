#include <Rcpp.h>
#include "spoa/include/spoa/spoa.hpp"
#include <vector>
#include <unordered_map>
#include <memory>
//

spoa::AlignmentType get_alignment_type(std::string s) {
    if (s == "local") {
        return spoa::AlignmentType::kSW;
    } else if (s == "global") {
        return spoa::AlignmentType::kNW;
    } else if (s == "semi.global") {
        return spoa::AlignmentType::kOV;
    }
    Rcpp::stop("Error: invalid alignment algorithm '%s'", s);
}

std::unique_ptr<spoa::AlignmentEngine> get_alignment_engine(
        std::string type,
        std::int8_t m,
        std::int8_t n,
        std::int8_t g,
        std::int8_t e,
        std::int8_t q,
        std::int8_t c
        ) {
    spoa::AlignmentType aligntype = get_alignment_type(type);
    return spoa::AlignmentEngine::Create(aligntype, m, n, g, e, q, c);
}

// [[Rcpp::export]]
Rcpp::String spoa_consensus(
        std::vector<std::string> seq,
        std::string algorithm,
        int m,
        int n,
        int g,
        int e,
        int q,
        int c,
        std::vector<std::uint32_t> w
    ) {
    auto alignment_engine = get_alignment_engine(algorithm, m, n, g, e, q, c);
    spoa::Graph graph{};
    for (std::size_t i = 0; i < seq.size(); i++) {
        auto alignment = alignment_engine->Align(seq[i], graph);
        graph.AddAlignment(alignment, seq[i], w[i]);
    }
    auto consensus = graph.GenerateConsensus();
    return consensus;
}

// [[Rcpp::export]]
Rcpp::String spoa_consensus_dblqual(
        std::vector<std::string> seq,
        std::vector<std::vector<std::double_t>> qual,
        std::string algorithm,
        int m,
        int n,
        int g,
        int e,
        int q,
        int c,
        std::vector<std::uint32_t> w
) {
    auto alignment_engine = get_alignment_engine(algorithm, m, n, g, e, q, c);
    spoa::Graph graph{};
    for (std::size_t i = 0; i < seq.size(); i++) {
        auto alignment = alignment_engine->Align(seq[i], graph);
        auto q = std::vector<std::uint32_t>();
        q.reserve(seq[i].size());
        for (std::size_t j = 0; j < seq[i].size(); j++){
            q.push_back(qual[i][j] * w[i]);
        }
        graph.AddAlignment(alignment, seq[i].c_str(), seq[i].size(), q);
    }
    auto consensus = graph.GenerateConsensus();
    return consensus;
}

// [[Rcpp::export]]
Rcpp::String spoa_consensus_intqual(
        std::vector<std::string> seq,
        std::vector<std::vector<std::uint32_t>> qual,
        std::string algorithm,
        int m,
        int n,
        int g,
        int e,
        int q,
        int c,
        std::vector<std::uint32_t> w
) {
    auto alignment_engine = get_alignment_engine(algorithm, m, n, g, e, q, c);
    spoa::Graph graph{};
    for (std::size_t i = 0; i < seq.size(); i++) {
        auto alignment = alignment_engine->Align(seq[i], graph);
        if (w[i] > 1) {
            auto q = std::vector<std::uint32_t>();
            q.reserve(seq[i].size());
            for (std::uint32_t qi: qual[i]) {
                q.push_back(qi * w[i]);
            }
            graph.AddAlignment(alignment, seq[i].c_str(), seq[i].size(), q);
        } else {
            graph.AddAlignment(alignment, seq[i].c_str(), seq[i].size(), qual[i]);
        }
    }
    auto consensus = graph.GenerateConsensus();
    return consensus;
}

// [[Rcpp::export]]
std::vector<std::string> spoa_align(
        std::vector<std::string> seq,
        std::string algorithm,
        int m,
        int n,
        int g,
        int e,
        int q,
        int c,
        std::vector<std::uint32_t> w
    ) {
    auto alignment_engine = get_alignment_engine(algorithm, m, n, g, e, q, c);
    spoa::Graph graph{};
    for (std::size_t i = 0; i < seq.size(); i++) {
        auto alignment = alignment_engine->Align(seq[i], graph);
        graph.AddAlignment(alignment, seq[i], w[i]);
    }

    std::vector<std::string> msa = graph.GenerateMultipleSequenceAlignment();
    return msa;
}

// [[Rcpp::export]]
std::vector<std::string> spoa_align_dblqual(
        std::vector<std::string> seq,
        std::vector<std::vector<std::double_t>> qual,
        std::string algorithm,
        int m,
        int n,
        int g,
        int e,
        int q,
        int c,
        std::vector<std::uint32_t> w
) {
    auto alignment_engine = get_alignment_engine(algorithm, m, n, g, e, q, c);
    spoa::Graph graph{};
    for (std::size_t i = 0; i < seq.size(); i++) {
        auto alignment = alignment_engine->Align(seq[i], graph);
        auto q = std::vector<std::uint32_t>();
        q.reserve(seq[i].size());
        for (std::size_t j = 0; j < seq[i].size(); j++) {
            q.push_back(qual[i][j] * w[i]);
        }
        graph.AddAlignment(alignment, seq[i].c_str(), seq[i].size(), q);
    }

    std::vector<std::string> msa = graph.GenerateMultipleSequenceAlignment();
    return msa;
}

// [[Rcpp::export]]
std::vector<std::string> spoa_align_intqual(
        std::vector<std::string> seq,
        std::vector<std::vector<std::uint32_t>> qual,
        std::string algorithm,
        int m,
        int n,
        int g,
        int e,
        int q,
        int c,
        std::vector<std::uint32_t> w
) {
    auto alignment_engine = get_alignment_engine(algorithm, m, n, g, e, q, c);
    spoa::Graph graph{};
    for (unsigned i = 0; i < seq.size(); i++) {
        auto alignment = alignment_engine->Align(seq[i], graph);
        if (w[i] > 1) {
            auto q = std::vector<std::uint32_t>();
            q.reserve(seq[i].size());
            for (std::uint32_t qi: qual[i]) {
                q.push_back(qi * w[i]);
            }
            graph.AddAlignment(alignment, seq[i].c_str(), seq[i].size(), q);
        } else {
            graph.AddAlignment(alignment, seq[i].c_str(), seq[i].size(), qual[i]);
        }
    }

    std::vector<std::string> msa = graph.GenerateMultipleSequenceAlignment();
    return msa;
}

//' Generate SPOA graph from sequences
//'
//'
//' @param seq (`character` vector) sequences to be aligned
//' @param algorithm (`character` string) alignment algorithm: "local", "global",
//' or "semi.global"
//' @param m (`integer`) match score
//' @param n (`integer`) mismatch score
//' @param g (`integer`) gap open penalty
//' @param e (`integer`) gap extend penalty
//' @param q (`integer`) second gap open penalty (for convex gap model)
//' @param c (`integer`) second gap extend penalty (for convex gap model)
//' @param w (`integer` vector) weights for each sequence
//'
//' @return A list with two data frames: nodes and edges of the SPOA graph
// [[Rcpp::export]]
Rcpp::List spoa_graph(
        std::vector<std::string> seq,
        std::string algorithm,
        int m,
        int n,
        int g,
        int e,
        int q,
        int c,
        std::vector<std::uint32_t> w
    ) {
  // Rcpp::Rcout << "Creating SPOA graph..." << std::endl;
    auto alignment_engine = get_alignment_engine(algorithm, m, n, g, e, q, c);
    spoa::Graph graph{};
    for (std::size_t i = 0; i < seq.size(); i++) {
        auto alignment = alignment_engine->Align(seq[i], graph);
        graph.AddAlignment(alignment, seq[i], w[i]);
    }

    // Rcpp::Rcout << "SPOA graph created. Reading edges..." << std::endl;
    auto & edges = graph.edges();
    std::unordered_map<spoa::Graph::Edge *, int> edge_id_map;

    Rcpp::IntegerVector edge_ids(edges.size());
    Rcpp::IntegerVector edge_tails(edges.size());
    Rcpp::IntegerVector edge_heads(edges.size());
    Rcpp::List edge_labels(edges.size());
    Rcpp::IntegerVector edge_weights(edges.size());

    int edge_id = 0;
    for (const auto & edge : edges) {
      // Rcpp::Rcout << "Reading edge " << edge_id << "..." << std::endl;
      edge_id_map[edge.get()] = edge_id;
      edge_ids[edge_id] = edge_id;
      edge_tails[edge_id] = edge->tail->id;
      edge_heads[edge_id] = edge->head->id;
      Rcpp::IntegerVector labels(edge->labels.size());
      for (size_t j = 0; j < edge->labels.size(); j++) {
        labels[j] = edge->labels[j];
      }
      edge_labels[edge_id] = labels;
      edge_weights[edge_id] = edge->weight;
      edge_id++;
    }

    // Rcpp::Rcout << "Creating edge list..." << std::endl;
    Rcpp::List edge_list = Rcpp::List::create(
      Rcpp::Named("id") = edge_ids,
      Rcpp::Named("tail") = edge_tails,
      Rcpp::Named("head") = edge_heads,
      Rcpp::Named("labels") = edge_labels,
      Rcpp::Named("weight") = edge_weights
    );
    edge_list.attr("class") = "data.frame";
    edge_list.attr("row.names") = Rcpp::seq(1, edges.size());

    // Rcpp::Rcout << "Reading nodes..." << std::endl;
    const auto & nodes = graph.nodes();
    Rcpp::IntegerVector node_ids(nodes.size());
    Rcpp::IntegerVector node_codes(nodes.size());
    Rcpp::List node_inedges(nodes.size());
    Rcpp::List node_outedges(nodes.size());
    Rcpp::List node_aligned_nodes(nodes.size());

    int i = 0;
    for (const auto & node : nodes) {
      node_ids[i] = node->id;
      node_codes[i] = node->code;
      Rcpp::IntegerVector inedges(node->inedges.size());
      for (size_t j = 0; j < node->inedges.size(); j++) {
        inedges[j] = edge_id_map[node->inedges[j]];
      }
      node_inedges[i] = inedges;
      Rcpp::IntegerVector outedges(node->outedges.size());
      for (size_t j = 0; j < node->outedges.size(); j++) {
        outedges[j] = edge_id_map[node->outedges[j]];
      }
      node_outedges[i] = outedges;
      Rcpp::IntegerVector aligned_nodes(node->aligned_nodes.size());
      for (size_t j = 0; j < node->aligned_nodes.size(); j++) {
        aligned_nodes[j] = node->aligned_nodes[j]->id;
      }
      node_aligned_nodes[i] = aligned_nodes;
      i++;
    }

    // Rcpp::Rcout << "Creating node list..." << std::endl;
    Rcpp::List node_list = Rcpp::List::create(
      Rcpp::Named("id") = node_ids,
      Rcpp::Named("code") = node_codes,
      Rcpp::Named("inedges") = node_inedges,
      Rcpp::Named("outedges") = node_outedges,
      Rcpp::Named("aligned_nodes") = node_aligned_nodes
    );
    node_list.attr("class") = "data.frame";
    node_list.attr("row.names") = Rcpp::seq(1, nodes.size());


    // Rcpp::Rcout << "Returning SPOA graph..." << std::endl;
    return Rcpp::List::create(
        Rcpp::Named("nodes") = node_list,
        Rcpp::Named("edges") = edge_list
    );
}

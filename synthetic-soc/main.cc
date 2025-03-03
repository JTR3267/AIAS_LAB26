#include "SyntheticSimTop.hh"

int main(int argc, char** argv) {
	// Step 3. Instantiate a top-level simulation instance
	acalsim::top = std::make_shared<SyntheticSimTop>();
	acalsim::top->init(argc, argv);
	acalsim::top->run();
	acalsim::top->finish();
	return 0;
}

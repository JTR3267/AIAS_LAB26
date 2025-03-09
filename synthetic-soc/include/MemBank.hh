#ifndef SYNTHETIC_SOC_INCLUDE_MEMBANK_HH_
#define SYNTHETIC_SOC_INCLUDE_MEMBANK_HH_

#include <cstdint>
#include <functional>
#include <memory>
#include <string>

#include "ACALSim.hh"

class MemReqPacket;

/**
 * @class MemBank
 * @brief Represents a memory bank in the synthetic simulator.
 *
 * This class models a memory bank that manages a contiguous block of memory,
 * providing read and write operations for computing units such as Processing
 * Elements (PEs). The class supports a user-defined address legalizer, which
 * allows customization of address mapping (e.g., low/high order interleaving)
 * without modifying the model implementation.
 */
class MemBank : public acalsim::CPPSimBase {
public:
	/// Type alias for memory addresses used in the memory bank.
	using addr_t = uint32_t;

public:
	/**
	 * @brief Constructs a memory bank with specified parameters.
	 * @param _name The name assigned to this memory bank instance.
	 * @param _mem_ptr Shared pointer to the global memory buffer.
	 * @param _base_addr Base address of the global memory.
	 * @param _mem_size Total size of the global memory in bytes.
	 * @param _line_size Size of a memory line in bytes (alignment unit).
	 * @param _addr_legalizer Function to legalize addresses, enabling custom mapping (e.g., low/high order
	 * interleaving).
	 */
	MemBank(const std::string&                  _name,
	        std::shared_ptr<uint8_t[]>          _mem_ptr,
	        addr_t                              _base_addr,
	        size_t                              _mem_size,
	        size_t                              _line_size,
	        std::function<bool(addr_t, size_t)> _addr_boundary_check);

	void handlePkt(MemReqPacket* _pkt);

	static std::string getStandardizedName(size_t _idx) { return "MemBank-" + std::to_string(_idx); }

protected:
	/**
	 * @brief Reads data from the memory bank to a destination buffer.
	 * @param _dest_ptr Pointer to the destination buffer for the read data.
	 * @param _addr Address in the memory bank to read from.
	 * @param _size Number of bytes to read.
	 */
	void memRead(uint8_t* _dest_ptr, addr_t _addr, size_t _size) const;

	/**
	 * @brief Writes data from a source buffer to the memory bank.
	 * @param _src_ptr Pointer to the source buffer containing the data to write.
	 * @param _addr Address in the memory bank to write to.
	 * @param _size Number of bytes to write.
	 */
	void memWrite(uint8_t* _src_ptr, addr_t _addr, size_t _size);

	/**
	 * @brief Checks if a memory access stays within the bank's boundaries.
	 * @param _addr Starting address of the memory access.
	 * @param _size Size of the memory access in bytes.
	 * @return True if the access is within bounds, false otherwise.
	 */
	bool checkBoundary(addr_t _addr, size_t _size) const;

private:
	std::shared_ptr<uint8_t[]> mem_ptr_   = nullptr;  ///< Pointer to the global memory buffer.
	addr_t                     base_addr_ = 0;        ///< Base address of the global memory.
	size_t                     mem_size_  = 0;        ///< Total size of the global memory in bytes.
	size_t                     line_size_ = 0;        ///< Size of a memory line in bytes.

	std::function<bool(addr_t, size_t)> addr_boundary_check_ =
	    nullptr;  ///< User-defined function for address mapping customization.
};

#endif  // SYNTHETIC_SOC_INCLUDE_MEMBANK_HH_

module;

#include "kernel/common.hpp"

export module twinning.kernel.tool.data.serialization.xml.common;
import twinning.kernel.utility;
import twinning.kernel.dependency.tinyxml2;

export namespace Twinning::Kernel::Tool::Data::Serialization::Xml {

	struct Common {

		// ReSharper disable CppInconsistentNaming

		class TinyXml2Printer :
			public Dependency::tinyxml2::XMLPrinter {

		protected:

			virtual auto PrintSpace(
				int depth
			) -> void override {
				for (auto index = 0; index < depth; ++index) {
					thiz.Putc('\t');
				}
			}

		};

		template <class T, int INITIAL_SIZE>
		struct TinyXml2DynArrayImitator {
			T *         _mem;
			T           _pool[INITIAL_SIZE];
			std::size_t _allocated;
			std::size_t _size;
		};

		struct TinyXml2PrinterImitator {
			virtual                                    ~TinyXml2PrinterImitator() = 0;
			bool                                       _elementJustOpened;
			TinyXml2DynArrayImitator<char const *, 10> _stack;
			bool                                       _firstElement;
			void *                                     _fp;
			int                                        _depth;
			int                                        _textDepth;
			bool                                       _processEntities;
			bool                                       _compactMode;
			bool                                       _entityFlag[64];
			bool                                       _restrictedEntityFlag[64];
			TinyXml2DynArrayImitator<char, 20>         _buffer;
		};

		// ReSharper restore CppInconsistentNaming

		// NOTE: EXPLAIN: maybe failed if api changed
		static_assert(sizeof(TinyXml2PrinterImitator) == sizeof(Dependency::tinyxml2::XMLPrinter));

		inline static auto move_printer_buffer_if_can(
			Dependency::tinyxml2::XMLPrinter & printer
		) -> String {
			auto & printer_imitator = unsafe_cast<TinyXml2PrinterImitator>(printer);
			auto   buffer_data = make_pointer_unsafe<Character>(printer_imitator._buffer._mem);
			auto   buffer_size = make_box<Size>(printer_imitator._buffer._size);
			auto   buffer_capacity = make_box<Size>(printer_imitator._buffer._allocated);
			auto   result = String{};
			assert_test(buffer_size > 0_sz);
			if (printer_imitator._buffer._mem == printer_imitator._buffer._pool) {
				result.assign(make_string_view(buffer_data, buffer_size - 1_sz));
			}
			else {
				// TODO: steal data is danger
				result.bind(buffer_data, buffer_size - 1_sz, buffer_capacity);
				printer_imitator._buffer._mem = printer_imitator._buffer._pool;
				printer_imitator._buffer._size = 0;
				printer_imitator._buffer._allocated = 20;
			}
			return result;
		}

	};

}

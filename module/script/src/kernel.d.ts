/**
 * JavaScript interface of Kernel
 * @version 160
 */
declare namespace Twinning.Kernel {

	/** 内部类型定义模板 */
	class T {

		/** 不存在的属性，用于避免TS类型兼容规则对内部类型的影响 */
		private _T: any;

		// ----------------

		/* 通用操作 */

		/** 默认 构造 */
		static default(): T;

		/** 复制 构造 */
		static copy(it: T): T;

		// ----------------

		/** JS值 操作 */

		/** JS值 类型 */
		static Value: any;

		/** JS值 构造 */
		static value(it: typeof T.Value): T;

		/** JS值 getter */
		get value(): typeof T.Value;

		/** JS值 setter */
		set value(it: typeof T.Value);

		// ----------------

		/** 其他 */

	}

	// ----------------

	/** 无值 */
	type Void = void;

	// ----------------

	/** 布尔值 */
	class Boolean {

		private _Boolean;

		// ----------------

		static default(): Boolean;

		static copy(it: Boolean): Boolean;

		// ----------------

		static Value: boolean;

		static value(it: typeof Boolean.Value): Boolean;

		get value(): typeof Boolean.Value;

		set value(it: typeof Boolean.Value);

	}

	// ----------------

	/** 整数 */
	class Integer {

		private _Integer;

		// ----------------

		static default(): Integer;

		static copy(it: Integer): Integer;

		// ----------------

		static Value: bigint;

		static value(it: typeof Integer.Value): Integer;

		get value(): typeof Integer.Value;

		set value(it: typeof Integer.Value);

	}

	// ----------------

	/** 32位无符号整数 */
	class IntegerU32 {

		private _IntegerU32;

		// ----------------

		static default(): IntegerU32;

		static copy(it: IntegerU32): IntegerU32;

		// ----------------

		static Value: bigint;

		static value(it: typeof IntegerU32.Value): IntegerU32;

		get value(): typeof IntegerU32.Value;

		set value(it: typeof IntegerU32.Value);

	}

	// ----------------

	/** 表征尺寸的整数，表现为64位无符号整数 */
	class Size {

		private _Size;

		// ----------------

		static default(): Size;

		static copy(it: Size): Size;

		// ----------------

		static Value: bigint;

		static value(it: typeof Size.Value): Size;

		get value(): typeof Size.Value;

		set value(it: typeof Size.Value);

	}

	/** Optional包装的Path */
	class SizeOptional {

		private _SizeOptional;

		// ----------------

		static default(): SizeOptional;

		static copy(it: SizeOptional): SizeOptional;

		// ----------------

		static Value: null | bigint;

		static value(it: typeof SizeOptional.Value): SizeOptional;

		get value(): typeof SizeOptional.Value;

		set value(it: typeof SizeOptional.Value);

	}

	// ----------------

	/** 字符串 */
	class String {

		private _String;

		// ----------------

		static default(): String;

		static copy(it: String): String;

		// ----------------

		static Value: string;

		static value(it: typeof String.Value): String;

		get value(): typeof String.Value;

		set value(it: typeof String.Value);

	}

	/** 字符串列表 */
	class StringList {

		private _StringList;

		// ----------------

		static default(): StringList;

		static copy(it: StringList): StringList;

		// ----------------

		static Value: Array<string>;

		static value(it: typeof StringList.Value): StringList;

		get value(): typeof StringList.Value;

		set value(it: typeof StringList.Value);

	}

	/** 字符串映射表 */
	class StringMap {

		private _StringMap;

		// ----------------

		static default(): StringMap;

		static copy(it: StringMap): StringMap;

		// ----------------

		static Value: Record<string, string>;

		static value(it: typeof StringMap.Value): StringMap;

		get value(): typeof StringMap.Value;

		set value(it: typeof StringMap.Value);

	}

	// ----------------

	/** 文件路径 */
	class Path {

		private _Path;

		// ----------------

		static default(): Path;

		static copy(it: Path): Path;

		// ----------------

		static Value: string;

		static value(it: typeof Path.Value): Path;

		get value(): typeof Path.Value;

		set value(it: typeof Path.Value);

	}

	/** Optional包装的Path */
	class PathOptional {

		private _PathOptional;

		// ----------------

		static default(): PathOptional;

		static copy(it: PathOptional): PathOptional;

		// ----------------

		static Value: null | string;

		static value(it: typeof PathOptional.Value): PathOptional;

		get value(): typeof PathOptional.Value;

		set value(it: typeof PathOptional.Value);

	}

	/** 文件路径列表 */
	class PathList {

		private _PathList;

		// ----------------

		static default(): PathList;

		static copy(it: PathList): PathList;

		// ----------------

		static Value: Array<string>;

		static value(it: typeof PathList.Value): PathList;

		get value(): typeof PathList.Value;

		set value(it: typeof PathList.Value);

	}

	// ----------------

	/** 字节，8位无符号整数 */
	class Byte {

		private _Byte;

		// ----------------

		static default(): Byte;

		static copy(it: Byte): Byte;

		// ----------------

		static Value: bigint;

		static value(it: typeof Byte.Value): Byte;

		get value(): typeof Byte.Value;

		set value(it: typeof Byte.Value);

	}

	// ----------------

	/** 二进制容器 */
	class Binary {

		private _Binary;

		// ----------------

		static default(): Binary;

		static copy(it: Binary): Binary;

		// ----------------

		static Value: ArrayBuffer;

		static value(it: typeof Binary.Value): Binary;

		get value(): typeof Binary.Value;

		set value(it: typeof Binary.Value);

		// ----------------

		/**
		 * 根据所给尺寸构造
		 * @param size 尺寸
		 * @returns 对象
		 */
		static build(
			size: Size,
		): Binary;

		// ----------------

		/**
		 * 重置数组
		 * @returns 无
		 */
		reset(
		): Void;

		/**
		 * 设置尺寸
		 * @param size 尺寸
		 * @returns 无
		 */
		resize(
			size: Size,
		): Void;

		// ----------------

		/**
		 * 获取序列尺寸
		 * @returns 序列尺寸
		 */
		size(
		): Size;

		// ----------------

		/**
		 * 获取观测本序列的视图
		 * @returns 观测本序列的视图
		 */
		view(
		): BinaryView;

		// ----------------

		/**
		 * 移交内存的所有权给所返回的ArrayBuffer对象，调用之后对象表现为重置之后的状态
		 * @returns 持有所有权的ArrayBuffer
		 */
		release(
		): typeof Binary.Value;

	}

	// ----------------

	/** 二进制视图 */
	class BinaryView {

		private _BinaryView;

		// ----------------

		static default(): BinaryView;

		static copy(it: BinaryView): BinaryView;

		// ----------------

		static Value: ArrayBuffer;

		static value(it: typeof BinaryView.Value): BinaryView;

		get value(): typeof BinaryView.Value;

		set value(it: typeof BinaryView.Value);

		// ----------------

		/**
		 * 获取视图尺寸
		 * @returns 视图尺寸
		 */
		size(
		): Size;

		// ----------------

		/**
		 * 获取子视图
		 * @param begin 起始位置
		 * @param count 元素数目
		 * @returns 子视图
		 */
		sub(
			begin: Size,
			count: Size,
		): BinaryView;

	}

	/** 变量二进制视图 */
	type VariableBinaryView = BinaryView;

	/** 常量二进制视图 */
	type ConstantBinaryView = BinaryView;

	// ----------------

	/** 二进制流视图 */
	class BinaryStreamView {

		private _BinaryStreamView;

		// ----------------

		static default(): BinaryStreamView;

		static copy(it: BinaryStreamView): BinaryStreamView;

		// ----------------

		/**
		 * 使用视图作为观测对象，初始流位置为0
		 * @param list 观测对象
		 * @returns 对象
		 */
		static build(
			list: BinaryView,
		): BinaryStreamView;

		// ----------------

		/**
		 * 获取视图尺寸
		 * @returns 视图尺寸
		 */
		size(
		): Size;

		// ----------------

		/**
		 * 获取流所处的位置，即已流经的字节数
		 * @returns 流所处的位置
		 */
		position(
		): Size;

		/**
		 * 设置流所处的位置
		 * @param position 位置，不大于视图的尺寸
		 * @returns 无
		 */
		set_position(
			position: Size,
		): Void;

		// ----------------

		/**
		 * 获取观测完整序列的视图，即 [ 0, size() )
		 * @returns 观测完整序列的视图
		 */
		view(
		): BinaryView;

		/**
		 * 获取包含已流经序列的流，即 [ 0, position() )
		 * @returns 观测包含已流经序列的流
		 */
		split_taken(
		): BinaryStreamView;

	}

	/** 输入二进制流视图 */
	type InputBinaryStreamView = BinaryStreamView;

	/** 输出二进制流视图 */
	type OutputBinaryStreamView = BinaryStreamView;

	// ----------------

	/** 字符串视图 */
	class StringView {

		private _StringView;

		// ----------------

		static default(): StringView;

		static copy(it: StringView): StringView;

		// ----------------

		/**
		 * 获取视图尺寸
		 * @returns 视图尺寸
		 */
		size(
		): Size;

		// ----------------

		/**
		 * 获取子视图
		 * @param begin 起始位置
		 * @param count 元素数目
		 * @returns 子视图
		 */
		sub(
			begin: Size,
			count: Size,
		): StringView;

	}

	/** 变量字符串视图 */
	type VariableStringView = StringView;

	/** 常量字符串视图 */
	type ConstantStringView = StringView;

	// ----------------

	/** 字符串流视图 */
	class StringStreamView {

		private _StringStreamView;

		// ----------------

		static default(): StringStreamView;

		static copy(it: StringStreamView): StringStreamView;

		// ----------------

		/**
		 * 使用视图作为观测对象，初始流位置为0
		 * @param list 观测对象
		 * @returns 对象
		 */
		static build(
			list: StringView,
		): StringStreamView;

		// ----------------

		/**
		 * 获取视图尺寸
		 * @returns 视图尺寸
		 */
		size(
		): Size;

		// ----------------

		/**
		 * 获取流所处的位置，即已流经的字符数
		 * @returns 流所处的位置
		 */
		position(
		): Size;

		/**
		 * 设置流所处的位置
		 * @param position 位置，不大于视图的尺寸
		 * @returns 无
		 */
		set_position(
			position: Size,
		): Void;

		// ----------------

		/**
		 * 获取观测完整序列的视图，即 [ 0, size() )
		 * @returns 观测完整序列的视图
		 */
		view(
		): StringView;

		/**
		 * 获取包含已流经序列的流，即 [ 0, position() )
		 * @returns 观测包含已流经序列的流
		 */
		split_taken(
		): StringStreamView;

	}

	/** 输入字符串流视图 */
	type InputStringStreamView = StringStreamView;

	/** 输出字符串流视图 */
	type OutputStringStreamView = StringStreamView;

	// ----------------

	/** 表示法 */
	namespace Notation {

		/** Json */
		namespace Json {

			/** 值 */
			type JS_Value = undefined | null | boolean | bigint | number | string | JS_Value[] | {[key: string]: JS_Value};

			/** 值 */
			class Value<TConstraint extends JS_Value = JS_Value> {

				private _Notation_Json_Value: TConstraint;

				// ----------------

				static default<Constraint extends JS_Value>(): Value<Constraint>;

				static copy<Constraint extends JS_Value>(it: Value<Constraint>): Value<Constraint>;

				// ----------------

				static value<TConstraint extends JS_Value>(it: TConstraint): Value<TConstraint>;

				get value(): TConstraint;

				set value(it: TConstraint);

			}

		}

		/** Xml */
		namespace Xml {

			/** 结点类型 */
			type JS_Type = 'element' | 'text' | 'comment';

			/** 元素 */
			type JS_Element = {
				/** 名称 */
				name: string,
				/** 属性 */
				attribute: Record<string, string>,
				/** 子结点 */
				child: Array<JS_Node>,
			};

			/** 文本 */
			type JS_Text = {
				/** 值 */
				value: string,
				/** 是否为cdata */
				cdata: boolean,
			};

			/** 注释 */
			type JS_Comment = {
				/** 值 */
				value: string,
			};

			/** 元素结点 */
			type JS_ElementNode = {
				type: 'element',
				value: JS_Element,
			};

			/** 文本结点 */
			type JS_TextNode = {
				type: 'text',
				value: JS_Text,
			};

			/** 注释结点 */
			type JS_CommentNode = {
				type: 'comment',
				value: JS_Comment,
			};

			/** 结点 */
			type JS_Node = JS_ElementNode | JS_TextNode | JS_CommentNode;

			/** 结点 */
			class Node<TConstraint extends JS_Node = JS_Node> {

				private _Notation_Xml_Node: TConstraint;

				// ----------------

				static default<Constraint extends JS_Node>(): Node<Constraint>;

				static copy<Constraint extends JS_Node>(it: Node<Constraint>): Node<Constraint>;

				// ----------------

				static value<Constraint extends JS_Node>(it: Constraint): Node<Constraint>;

				get value(): TConstraint;

				set value(it: TConstraint);

			}

		}

	}

	/** 图像 */
	namespace Image {

		/** 表征图像尺寸的整数组 */
		class ImageSize {

			private _Image_ImageSize;

			// ----------------

			static default(): ImageSize;

			static copy(it: ImageSize): ImageSize;

			// ----------------

			static Value: [bigint, bigint];

			static value(it: typeof ImageSize.Value): ImageSize;

			get value(): typeof ImageSize.Value;

			set value(it: typeof ImageSize.Value);

		}

		/** 表征图像位置的整数组 */
		class ImagePosition {

			private _Image_ImagePosition;

			// ----------------

			static default(): ImagePosition;

			static copy(it: ImagePosition): ImagePosition;

			// ----------------

			static Value: [bigint, bigint];

			static value(it: typeof ImagePosition.Value): ImagePosition;

			get value(): typeof ImagePosition.Value;

			set value(it: typeof ImagePosition.Value);

		}

		// ----------------

		/** 颜色 */
		class Color {

			private _Image_Color;

			// ----------------

			static default(): Color;

			static copy(it: Color): Color;

			// ----------------

			static Value: bigint;

			static value(it: typeof Color.Value): Color;

			get value(): typeof Color.Value;

			set value(it: typeof Color.Value);

		}

		/** Optional包装的颜色 */
		class ColorOptional {

			private _Image_ColorOptional;

			// ----------------

			static default(): ColorOptional;

			static copy(it: ColorOptional): ColorOptional;

			// ----------------

			static Value: null | bigint;

			static value(it: typeof ColorOptional.Value): ColorOptional;

			get value(): typeof ColorOptional.Value;

			set value(it: typeof ColorOptional.Value);

		}

		/** 颜色列表 */
		class ColorList {

			private _Image_ColorList;

			// ----------------

			static default(): ColorList;

			static copy(it: ColorList): ColorList;

			// ----------------

			static Value: Array<bigint>;

			static value(it: typeof ColorList.Value): ColorList;

			get value(): typeof ColorList.Value;

			set value(it: typeof ColorList.Value);

		}

		// ----------------

		/** 像素 */
		class Pixel {

			private _Image_Pixel;

			// ----------------

			static default(): Pixel;

			static copy(it: Pixel): Pixel;

			// ----------------

			static Value: [bigint, bigint, bigint, bigint];

			static value(it: typeof Pixel.Value): Pixel;

			get value(): typeof Pixel.Value;

			set value(it: typeof Pixel.Value);

		}

		// ----------------

		/** 图像视图 */
		class ImageView {

			private _Image_ImageView;

			// ----------------

			static default(): ImageView;

			static copy(it: ImageView): ImageView;

			// ----------------

			/**
			 * 获取视图尺寸
			 * @returns 视图尺寸
			 */
			size(
			): ImageSize;

			// ----------------

			/**
			 * 获取子视图
			 * @param position 起始位置
			 * @param size 尺寸
			 * @returns 子视图
			 */
			sub(
				position: ImagePosition,
				size: ImageSize,
			): ImageView;

			// ----------------

			/**
			 * 以像素填充视图
			 * @param pixel 像素
			 * @returns 无
			 */
			fill(
				pixel: Pixel,
			): Void;

			/**
			 * 以图像填充视图
			 * @param image 图像
			 * @returns 无
			 */
			draw(
				image: ImageView,
			): Void;

		}

		/** 变量图像视图 */
		type VariableImageView = ImageView;

		/** 常量图像视图 */
		type ConstantImageView = ImageView;

		// ----------------

		/** 图像 */
		class Image {

			private _Image_Image;

			// ----------------

			static default(): Image;

			static copy(it: Image): Image;

			// ----------------

			/**
			 * 根据所给尺寸构造图像
			 * @param size 图像尺寸
			 * @returns 对象
			 */
			static build(
				size: ImageSize,
			): Image;

			// ----------------

			/**
			 * 重置图像
			 * @returns 无
			 */
			reset(
			): Void;

			/**
			 * 分配新图像
			 * @param size 新图像的尺寸
			 * @returns 无
			 */
			allocate(
				size: ImageSize,
			): Void;

			// ----------------

			/**
			 * 获取图像尺寸
			 * @returns 图像尺寸
			 */
			size(
			): ImageSize;

			// ----------------

			/**
			 * 获取观测本图像的视图
			 * @returns 观测本图像的视图
			 */
			view(
			): ImageView;

		}

	}

	// ----------------

	/** 存储 */
	namespace Storage {

		/**
		 * 判断目标是否存在
		 * @param target 目标
		 * @returns 判断结果
		 */
		function exist(
			target: Path,
		): Boolean;

		/**
		 * 复制目标
		 * @param target 目标
		 * @param placement 位置，必须未被占用
		 * @param follow_link 跟随链接，复制其指向的实际目标
		 * @returns 无
		 */
		function copy(
			target: Path,
			placement: Path,
			follow_link: Boolean,
		): Void;

		/**
		 * 移动目标
		 * @param target 目标
		 * @param placement 位置，必须未被占用
		 * @returns 无
		 */
		function rename(
			target: Path,
			placement: Path,
		): Void;

		/**
		 * 删除目标
		 * @param target 目标
		 * @returns 无
		 */
		function remove(
			target: Path,
		): Void;

		// ----------------

		/**
		 * 判断目标是否存在且为链接
		 * @param target 目标
		 * @returns 判断结果
		 */
		function exist_link(
			target: Path,
		): Boolean;

		/**
		 * 创建链接
		 * @param target 目标
		 * @param referent 指向，可以不存在或为非法
		 * @param is_directory 指向是否为目录
		 * @returns 无
		 */
		function create_link(
			target: Path,
			referent: Path,
			is_directory: Boolean,
		): Void;

		/**
		 * 解析链接
		 * @param target 目标
		 * @returns 指向
		 */
		function resolve_link(
			target: Path,
		): Path;

		// ----------------

		/**
		 * 判断目标是否存在且为文件，对于链接，会解析其指向
		 * @param target 目标
		 * @returns 判断结果
		 */
		function exist_file(
			target: Path,
		): Boolean;

		/**
		 * 创建文件
		 * @param target 目标
		 * @returns 无
		 */
		function create_file(
			target: Path,
		): Void;

		/**
		 * 获取文件尺寸
		 * @param target 目标
		 * @returns 尺寸
		 */
		function size_file(
			target: Path,
		): Size;

		/**
		 * 修改文件尺寸
		 * @param target 目标
		 * @param size 尺寸
		 * @returns 无
		 */
		function resize_file(
			target: Path,
			size: Size,
		): Void;

		/**
		 * 读取文件
		 * @param target 目标
		 * @param offset 偏移
		 * @param data 内容
		 * @returns 无
		 */
		function read_file(
			target: Path,
			offset: Size,
			data: VariableBinaryView,
		): Void;

		/**
		 * 写入文件
		 * @param target 目标
		 * @param offset 偏移
		 * @param data 内容
		 * @returns 无
		 */
		function write_file(
			target: Path,
			offset: Size,
			data: ConstantBinaryView,
		): Void;

		// ----------------

		/**
		 * 判断目标是否存在且为目录，对于链接，会解析其指向
		 * @param target 目标
		 * @returns 判断结果
		 */
		function exist_directory(
			target: Path,
		): Boolean;

		/**
		 * 创建目录
		 * @param target 目标
		 * @returns 无
		 */
		function create_directory(
			target: Path,
		): Void;

		/**
		 * 列出目录下的子项
		 * @param target 目标
		 * @param depth 需要处理的深度，为空时处理所有层级
		 * @param follow_link 跟随链接
		 * @param allow_link 记录链接
		 * @param allow_file 记录文件
		 * @param allow_directory 记录目录
		 * @returns 子项列表
		 */
		function list_directory(
			target: Path,
			depth: SizeOptional,
			follow_link: Boolean,
			allow_link: Boolean,
			allow_file: Boolean,
			allow_directory: Boolean,
		): PathList;

	}

	/** 进程 */
	namespace Process {

		/**
		 * 获取工作目录
		 * @returns 工作目录
		 */
		function get_workspace(
		): Path;

		/**
		 * 获取环境变量
		 * @returns 环境变量列表
		 */
		function get_environment(
		): StringMap;

		// ----------------

		/**
		 * 运行子进程
		 * @param program 程序
		 * @param argument 参数（Posix）
		 * @param command 命令（Windows）
		 * @param workspace 工作目录
		 * @param environment 环境变量
		 * @param input 输入文件
		 * @param output 输出文件
		 * @param error 错误文件
		 * @returns 程序正常退出时，返回其退出码（截断N位后的32位无符号数，不同系统中N不同，Windows=32，Linux=8，Macintosh=24）
		 */
		function run_child(
			program: Path,
			argument: StringList,
			command: String,
			workspace: Path,
			environment: StringMap,
			input: Path,
			output: Path,
			error: Path,
		): IntegerU32;

	}

	// ----------------

	/** 工具 */
	namespace Tool {

		/** 数据 */
		namespace Data {

			/** 散列 */
			namespace Hashing {

				/** Fnv */
				namespace Fnv {

					/** 模式 */
					class Mode {

						private _Tool_Data_Hashing_Fnv_Mode;

						// ----------------

						static default(): Mode;

						static copy(it: Mode): Mode;

						// ----------------

						static Value: 'v0' | 'v1' | 'v1a';

						static value(it: typeof Mode.Value): Mode;

						get value(): typeof Mode.Value;

						set value(it: typeof Mode.Value);

					}

					/** 散列 */
					namespace Hash {

						/**
						 * 散列
						 * @param data 数据
						 * @param value 散列值
						 * @param mode 模式
						 * @param length 长度
						 */
						function process(
							data: ConstantBinaryView,
							value: Binary,
							mode: Mode,
							length: Size,
						): Void;

					}

				}

				/** Crc */
				namespace Crc {

					/** 模式 */
					class Mode {

						private _Tool_Data_Hashing_Crc_Mode;

						// ----------------

						static default(): Mode;

						static copy(it: Mode): Mode;

						// ----------------

						static Value: 'standard' | 'castagnoli';

						static value(it: typeof Mode.Value): Mode;

						get value(): typeof Mode.Value;

						set value(it: typeof Mode.Value);

					}

					/** 散列 */
					namespace Hash {

						/**
						 * 散列
						 * @param data 数据
						 * @param value 散列值
						 * @param mode 模式
						 * @param length 长度
						 */
						function process(
							data: ConstantBinaryView,
							value: Binary,
							mode: Mode,
							length: Size,
						): Void;

					}

				}

				/** Adler */
				namespace Adler {

					/** 模式 */
					class Mode {

						private _Tool_Data_Hashing_Adler_Mode;

						// ----------------

						static default(): Mode;

						static copy(it: Mode): Mode;

						// ----------------

						static Value: 'standard';

						static value(it: typeof Mode.Value): Mode;

						get value(): typeof Mode.Value;

						set value(it: typeof Mode.Value);

					}

					/** 散列 */
					namespace Hash {

						/**
						 * 散列
						 * @param data 数据
						 * @param value 散列值
						 * @param mode 模式
						 * @param length 长度
						 */
						function process(
							data: ConstantBinaryView,
							value: Binary,
							mode: Mode,
							length: Size,
						): Void;

					}

				}

				/** Md */
				namespace Md {

					/** 模式 */
					class Mode {

						private _Tool_Data_Hashing_Md_Mode;

						// ----------------

						static default(): Mode;

						static copy(it: Mode): Mode;

						// ----------------

						static Value: 'v2' | 'v4' | 'v5';

						static value(it: typeof Mode.Value): Mode;

						get value(): typeof Mode.Value;

						set value(it: typeof Mode.Value);

					}

					/** 散列 */
					namespace Hash {

						/**
						 * 散列
						 * @param data 数据
						 * @param value 散列值
						 * @param mode 模式
						 * @param length 长度
						 */
						function process(
							data: ConstantBinaryView,
							value: Binary,
							mode: Mode,
							length: Size,
						): Void;

					}

				}

				/** Sha */
				namespace Sha {

					/** 模式 */
					class Mode {

						private _Tool_Data_Hashing_Sha_Mode;

						// ----------------

						static default(): Mode;

						static copy(it: Mode): Mode;

						// ----------------

						static Value: 'v1' | 'v2' | 'v3';

						static value(it: typeof Mode.Value): Mode;

						get value(): typeof Mode.Value;

						set value(it: typeof Mode.Value);

					}

					/** 散列 */
					namespace Hash {

						/**
						 * 散列
						 * @param data 数据
						 * @param value 散列值
						 * @param mode 模式
						 * @param length 长度
						 */
						function process(
							data: ConstantBinaryView,
							value: Binary,
							mode: Mode,
							length: Size,
						): Void;

					}

				}

			}

			/** 编码 */
			namespace Encoding {

				/** Base */
				namespace Base {

					/** 模式 */
					class Mode {

						private _Tool_Data_Encoding_Base_Mode;

						// ----------------

						static default(): Mode;

						static copy(it: Mode): Mode;

						// ----------------

						static Value: 'v16_std' | 'v32_std' | 'v32_hex' | 'v64_std' | 'v64_url';

						static value(it: typeof Mode.Value): Mode;

						get value(): typeof Mode.Value;

						set value(it: typeof Mode.Value);

					}

					/** 编码 */
					namespace Encode {

						/**
						 * 编码
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param mode 模式
						 */
						function process(
							raw: InputBinaryStreamView,
							ripe: OutputBinaryStreamView,
							mode: Mode,
						): Void;

						/**
						 * 计算成品数据尺寸
						 * @param raw_size 原始数据尺寸
						 * @param ripe_size 成品数据尺寸
						 * @param mode 模式
						 */
						function estimate(
							raw_size: Size,
							ripe_size: Size,
							mode: Mode,
						): Void;

					}

					/** 解码 */
					namespace Decode {

						/**
						 * 解码
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param mode 模式
						 */
						function process(
							raw: OutputBinaryStreamView,
							ripe: InputBinaryStreamView,
							mode: Mode,
						): Void;

						/**
						 * 计算原始数据尺寸
						 * @param raw_size 原始数据尺寸
						 * @param ripe_size 成品数据尺寸
						 * @param mode 模式
						 */
						function estimate(
							raw_size: Size,
							ripe_size: Size,
							mode: Mode,
						): Void;

					}

				}

			}

			/** 加密 */
			namespace Encryption {

				/** Exor */
				namespace Exor {

					/** 加密 */
					namespace Encrypt {

						/**
						 * 加密
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param key 密钥
						 */
						function process(
							raw: InputBinaryStreamView,
							ripe: OutputBinaryStreamView,
							key: ConstantBinaryView,
						): Void;

					}

				}

				/** Rijndael */
				namespace Rijndael {

					/** 模式 */
					class Mode {

						private _Tool_Data_Encrypt_Rijndael_Mode;

						// ----------------

						static default(): Mode;

						static copy(it: Mode): Mode;

						// ----------------

						static Value: 'ecb' | 'cbc' | 'cfb';

						static value(it: typeof Mode.Value): Mode;

						get value(): typeof Mode.Value;

						set value(it: typeof Mode.Value);

					}

					/** 加密 */
					namespace Encrypt {

						/**
						 * 加密
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param mode 模式
						 * @param block_size 块尺寸，允许16、24、32
						 * @param key 密钥，尺寸必须为16、24、32
						 * @param initialization_vector 初始向量，当模式为cbc或cfb时有效，此时尺寸必须与block_size一致
						 */
						function process(
							raw: InputBinaryStreamView,
							ripe: OutputBinaryStreamView,
							mode: Mode,
							block_size: Integer,
							key: ConstantBinaryView,
							initialization_vector: ConstantBinaryView,
						): Void;

					}

					/** 解密 */
					namespace Decrypt {

						/**
						 * 解密
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param mode 模式
						 * @param block_size 块尺寸，允许16、24、32
						 * @param key 密钥，尺寸必须为16、24、32
						 * @param initialization_vector 初始向量，当模式为cbc或cfb时有效，此时尺寸必须与block_size一致
						 */
						function process(
							raw: OutputBinaryStreamView,
							ripe: InputBinaryStreamView,
							mode: Mode,
							block_size: Integer,
							key: ConstantBinaryView,
							initialization_vector: ConstantBinaryView,
						): Void;

					}

				}

			}

			/** 压缩 */
			namespace Compression {

				/** Deflate */
				namespace Deflate {

					/** 容器 */
					class Container {

						private _Tool_Data_Compress_Deflate_Container;

						// ----------------

						static default(): Container;

						static copy(it: Container): Container;

						// ----------------

						static Value: 'none' | 'zlib' | 'gzip';

						static value(it: typeof Container.Value): Container;

						get value(): typeof Container.Value;

						set value(it: typeof Container.Value);

					}

					/** 策略模式 */
					class StrategyMode {

						private _Tool_Data_Compress_Deflate_StrategyMode;

						// ----------------

						static default(): StrategyMode;

						static copy(it: StrategyMode): StrategyMode;

						// ----------------

						static Value: 'default_mode' | 'filtered' | 'huffman_only' | 'rle' | 'fixed';

						static value(it: typeof StrategyMode.Value): StrategyMode;

						get value(): typeof StrategyMode.Value;

						set value(it: typeof StrategyMode.Value);

					}

					/** 压缩 */
					namespace Compress {

						/**
						 * 压缩
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param container 容器
						 * @param level 压缩级别(0~9)
						 * @param window_exponent 窗口尺寸幂次(8~15)
						 * @param memory_level 内存级别(1~9)
						 * @param strategy_mode 策略模式
						 */
						function process(
							raw: InputBinaryStreamView,
							ripe: OutputBinaryStreamView,
							container: Container,
							level: Integer,
							window_exponent: Integer,
							memory_level: Integer,
							strategy_mode: StrategyMode,
						): Void;

						/**
						 * 计算成品数据尺寸上限
						 * @param raw_size 原始数据尺寸
						 * @param ripe_size_bound 成品数据尺寸上限
						 * @param container 容器
						 * @param level 压缩级别(0~9)
						 * @param window_exponent 窗口尺寸幂次(8~15)
						 * @param memory_level 内存级别(1~9)
						 * @param strategy_mode 策略模式
						 */
						function estimate(
							raw_size: Size,
							ripe_size_bound: Size,
							container: Container,
							level: Integer,
							window_exponent: Integer,
							memory_level: Integer,
							strategy_mode: StrategyMode,
						): Void;

					}

					/** 解压 */
					namespace Uncompress {

						/**
						 * 解压
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param container 容器
						 * @param window_exponent 窗口尺寸幂次(8~15)
						 */
						function process(
							raw: OutputBinaryStreamView,
							ripe: InputBinaryStreamView,
							container: Container,
							window_exponent: Integer,
						): Void;

					}

				}

				/** Bzip2 */
				namespace Bzip2 {

					/** 容器 */
					class Container {

						private _Tool_Data_Compress_Bzip2_Container;

						// ----------------

						static default(): Container;

						static copy(it: Container): Container;

						// ----------------

						static Value: 'none';

						static value(it: typeof Container.Value): Container;

						get value(): typeof Container.Value;

						set value(it: typeof Container.Value);

					}

					/** 压缩 */
					namespace Compress {

						/**
						 * 压缩
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param container 容器
						 * @param block_size 块尺寸(1~9)
						 * @param work_factor 工作因子(0~250，0==30)
						 */
						function process(
							raw: InputBinaryStreamView,
							ripe: OutputBinaryStreamView,
							container: Container,
							block_size: Integer,
							work_factor: Integer,
						): Void;

						/**
						 * 计算成品数据尺寸上限
						 * @param raw_size 原始数据尺寸
						 * @param ripe_size_bound 成品数据尺寸上限
						 * @param container 容器
						 */
						function estimate(
							raw_size: Size,
							ripe_size_bound: Size,
							container: Container,
						): Void;

					}

					/** 解压 */
					namespace Uncompress {

						/**
						 * 解压
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param container 容器
						 * @param small 是否使用少量内存
						 */
						function process(
							raw: OutputBinaryStreamView,
							ripe: InputBinaryStreamView,
							container: Container,
							small: Boolean,
						): Void;

					}

				}

				/** Bzip3 */
				namespace Bzip3 {

					/** 容器 */
					class Container {

						private _Tool_Data_Compress_Bzip3_Container;

						// ----------------

						static default(): Container;

						static copy(it: Container): Container;

						// ----------------

						static Value: 'none';

						static value(it: typeof Container.Value): Container;

						get value(): typeof Container.Value;

						set value(it: typeof Container.Value);

					}

					/** 压缩 */
					namespace Compress {

						/**
						 * 压缩
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param container 容器
						 * @param block_size 块尺寸(1~128MB)
						 */
						function process(
							raw: InputBinaryStreamView,
							ripe: OutputBinaryStreamView,
							container: Container,
							block_size: Integer,
						): Void;

						/**
						 * 计算成品数据尺寸上限
						 * @param raw_size 原始数据尺寸
						 * @param ripe_size_bound 成品数据尺寸上限
						 * @param container 容器
						 */
						function estimate(
							raw_size: Size,
							ripe_size_bound: Size,
							container: Container,
						): Void;

					}

					/** 解压 */
					namespace Uncompress {

						/**
						 * 解压
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param container 容器
						 */
						function process(
							raw: OutputBinaryStreamView,
							ripe: InputBinaryStreamView,
							container: Container,
						): Void;

					}

				}

				/** Lzma1 */
				namespace Lzma1 {

					/** 容器 */
					class Container {

						private _Tool_Data_Compress_Lzma1_Container;

						// ----------------

						static default(): Container;

						static copy(it: Container): Container;

						// ----------------

						static Value: 'alone';

						static value(it: typeof Container.Value): Container;

						get value(): typeof Container.Value;

						set value(it: typeof Container.Value);

					}

					/** 压缩 */
					namespace Compress {

						/**
						 * 压缩
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param container 容器
						 * @param level 压缩级别(0~9)
						 * @param dictionary_size 字典尺寸(-1或4K~128M)
						 * @param literal_context 字面量上下文(-1或0~8)
						 * @param literal_position 字面量位置(-1或0~4)
						 * @param position_bit 位置位(-1或0~4)
						 * @param fast_byte 快速字节(-1或0~255)
						 */
						function process(
							raw: InputBinaryStreamView,
							ripe: OutputBinaryStreamView,
							container: Container,
							level: Integer,
							dictionary_size: Integer,
							literal_context: Integer,
							literal_position: Integer,
							position_bit: Integer,
							fast_byte: Integer,
						): Void;

						/**
						 * 计算成品数据尺寸上限
						 * @param raw_size 原始数据尺寸
						 * @param ripe_size_bound 成品数据尺寸上限
						 * @param container 容器
						 */
						function estimate(
							raw_size: Size,
							ripe_size_bound: Size,
							container: Container,
						): Void;

					}

					/** 解压 */
					namespace Uncompress {

						/**
						 * 解压
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param container 容器
						 */
						function process(
							raw: OutputBinaryStreamView,
							ripe: InputBinaryStreamView,
							container: Container,
						): Void;

					}

				}

				/** Lzma2 */
				namespace Lzma2 {

					/** 容器 */
					class Container {

						private _Tool_Data_Compress_Lzma2_Container;

						// ----------------

						static default(): Container;

						static copy(it: Container): Container;

						// ----------------

						static Value: 'xz';

						static value(it: typeof Container.Value): Container;

						get value(): typeof Container.Value;

						set value(it: typeof Container.Value);

					}

					/** 压缩 */
					namespace Compress {

						/**
						 * 压缩
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param container 容器
						 * @param level 压缩级别(0~9)
						 */
						function process(
							raw: InputBinaryStreamView,
							ripe: OutputBinaryStreamView,
							container: Container,
							level: Integer,
						): Void;

						/**
						 * 计算成品数据尺寸上限
						 * @param raw_size 原始数据尺寸
						 * @param ripe_size_bound 成品数据尺寸上限
						 * @param container 容器
						 */
						function estimate(
							raw_size: Size,
							ripe_size_bound: Size,
							container: Container,
						): Void;

					}

					/** 解压 */
					namespace Uncompress {

						/**
						 * 解压
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param container 容器
						 */
						function process(
							raw: OutputBinaryStreamView,
							ripe: InputBinaryStreamView,
							container: Container,
						): Void;

					}

				}

				/** Lz4 */
				namespace Lz4 {

					/** 容器 */
					class Container {

						private _Tool_Data_Compress_Lz4_Container;

						// ----------------

						static default(): Container;

						static copy(it: Container): Container;

						// ----------------

						static Value: 'none' | 'frame';

						static value(it: typeof Container.Value): Container;

						get value(): typeof Container.Value;

						set value(it: typeof Container.Value);

					}

					/** 压缩 */
					namespace Compress {

						/**
						 * 压缩
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param container 容器
						 * @param use_high 是否使用高压缩比模式
						 * @param acceleration 加速比(1~65537，fast模式使用)
						 * @param level 压缩级别(1~12，high模式使用)
						 */
						function process(
							raw: InputBinaryStreamView,
							ripe: OutputBinaryStreamView,
							container: Container,
							use_high: Boolean,
							acceleration: Integer,
							level: Integer,
						): Void;

						/**
						 * 计算成品数据尺寸上限
						 * @param raw_size 原始数据尺寸
						 * @param ripe_size_bound 成品数据尺寸上限
						 * @param container 容器
						 */
						function estimate(
							raw_size: Size,
							ripe_size_bound: Size,
							container: Container,
						): Void;

					}

					/** 解压 */
					namespace Uncompress {

						/**
						 * 解压
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param container 容器
						 */
						function process(
							raw: OutputBinaryStreamView,
							ripe: InputBinaryStreamView,
							container: Container,
						): Void;

					}

				}

				/** Lzo */
				namespace Lzo {

					/** 容器 */
					class Container {

						private _Tool_Data_Compress_Lzo_Container;

						// ----------------

						static default(): Container;

						static copy(it: Container): Container;

						// ----------------

						static Value: 'none';

						static value(it: typeof Container.Value): Container;

						get value(): typeof Container.Value;

						set value(it: typeof Container.Value);

					}

					/** 系列 */
					class Series {

						private _Tool_Data_Compress_Lzo_Series;

						// ----------------

						static default(): Series;

						static copy(it: Series): Series;

						// ----------------

						static Value: 'v1' | 'v1a' | 'v1b' | 'v1c' | 'v1f' | 'v1x' | 'v1y' | 'v1z' | 'v2a';

						static value(it: typeof Series.Value): Series;

						get value(): typeof Series.Value;

						set value(it: typeof Series.Value);

					}

					/** 算法 */
					class Algorithm {

						private _Tool_Data_Compress_Lzo_Algorithm;

						// ----------------

						static default(): Algorithm;

						static copy(it: Algorithm): Algorithm;

						// ----------------

						static Value: 'v1' | 'v999';

						static value(it: typeof Algorithm.Value): Algorithm;

						get value(): typeof Algorithm.Value;

						set value(it: typeof Algorithm.Value);

					}

					/** 压缩 */
					namespace Compress {

						/**
						 * 压缩
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param container 容器
						 * @param series 系列
						 * @param algorithm 算法
						 * @param level 压缩级别
						 */
						function process(
							raw: InputBinaryStreamView,
							ripe: OutputBinaryStreamView,
							container: Container,
							series: Series,
							algorithm: Algorithm,
							level: Integer,
						): Void;

						/**
						 * 计算成品数据尺寸上限
						 * @param raw_size 原始数据尺寸
						 * @param ripe_size_bound 成品数据尺寸上限
						 * @param container 容器
						 * @param series 系列
						 * @param algorithm 算法
						 * @param level 压缩级别
						 */
						function estimate(
							raw_size: Size,
							ripe_size_bound: Size,
							container: Container,
							series: Series,
							algorithm: Algorithm,
							level: Integer,
						): Void;

					}

					/** 解压 */
					namespace Uncompress {

						/**
						 * 解压
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param container 容器
						 * @param series 系列
						 */
						function process(
							raw: OutputBinaryStreamView,
							ripe: InputBinaryStreamView,
							container: Container,
							series: Series,
						): Void;

					}

				}

				/** Lizard */
				namespace Lizard {

					/** 容器 */
					class Container {

						private _Tool_Data_Compress_Lizard_Container;

						// ----------------

						static default(): Container;

						static copy(it: Container): Container;

						// ----------------

						static Value: 'none';

						static value(it: typeof Container.Value): Container;

						get value(): typeof Container.Value;

						set value(it: typeof Container.Value);

					}

					/** 压缩 */
					namespace Compress {

						/**
						 * 压缩
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param container 容器
						 * @param level 压缩级别
						 */
						function process(
							raw: InputBinaryStreamView,
							ripe: OutputBinaryStreamView,
							container: Container,
							level: Integer,
						): Void;

						/**
						 * 计算成品数据尺寸上限
						 * @param raw_size 原始数据尺寸
						 * @param ripe_size_bound 成品数据尺寸上限
						 * @param container 容器
						 */
						function estimate(
							raw_size: Size,
							ripe_size_bound: Size,
							container: Container,
						): Void;

					}

					/** 解压 */
					namespace Uncompress {

						/**
						 * 解压
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param container 容器
						 */
						function process(
							raw: OutputBinaryStreamView,
							ripe: InputBinaryStreamView,
							container: Container,
						): Void;

					}

				}

				/** Brotli */
				namespace Brotli {

					/** 容器 */
					class Container {

						private _Tool_Data_Compress_Brotli_Container;

						// ----------------

						static default(): Container;

						static copy(it: Container): Container;

						// ----------------

						static Value: 'none';

						static value(it: typeof Container.Value): Container;

						get value(): typeof Container.Value;

						set value(it: typeof Container.Value);

					}

					/** 模式 */
					class Mode {

						private _Tool_Data_Compress_Brotli_Mode;

						// ----------------

						static default(): Mode;

						static copy(it: Mode): Mode;

						// ----------------

						static Value: 'generic' | 'text' | 'font';

						static value(it: typeof Mode.Value): Mode;

						get value(): typeof Mode.Value;

						set value(it: typeof Mode.Value);

					}

					/** 压缩 */
					namespace Compress {

						/**
						 * 压缩
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param container 容器
						 * @param quality 质量(0~11)
						 * @param window 窗口尺寸指数(10~24)
						 * @param mode 模式
						 */
						function process(
							raw: InputBinaryStreamView,
							ripe: OutputBinaryStreamView,
							container: Container,
							quality: Integer,
							window: Integer,
							mode: Mode,
						): Void;

						/**
						 * 计算成品数据尺寸上限
						 * @param raw_size 原始数据尺寸
						 * @param ripe_size_bound 成品数据尺寸上限
						 * @param container 容器
						 * @param quality 质量(0~11)
						 */
						function estimate(
							raw_size: Size,
							ripe_size_bound: Size,
							container: Container,
							quality: Integer,
						): Void;

					}

					/** 解压 */
					namespace Uncompress {

						/**
						 * 解压
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param container 容器
						 */
						function process(
							raw: OutputBinaryStreamView,
							ripe: InputBinaryStreamView,
							container: Container,
						): Void;

					}

				}

				/** Snappy */
				namespace Snappy {

					/** 容器 */
					class Container {

						private _Tool_Data_Compress_Snappy_Container;

						// ----------------

						static default(): Container;

						static copy(it: Container): Container;

						// ----------------

						static Value: 'none';

						static value(it: typeof Container.Value): Container;

						get value(): typeof Container.Value;

						set value(it: typeof Container.Value);

					}

					/** 压缩 */
					namespace Compress {

						/**
						 * 压缩
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param container 容器
						 */
						function process(
							raw: InputBinaryStreamView,
							ripe: OutputBinaryStreamView,
							container: Container,
						): Void;

						/**
						 * 计算成品数据尺寸上限
						 * @param raw_size 原始数据尺寸
						 * @param ripe_size_bound 成品数据尺寸上限
						 * @param container 容器
						 */
						function estimate(
							raw_size: Size,
							ripe_size_bound: Size,
							container: Container,
						): Void;

					}

					/** 解压 */
					namespace Uncompress {

						/**
						 * 解压
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param container 容器
						 */
						function process(
							raw: OutputBinaryStreamView,
							ripe: InputBinaryStreamView,
							container: Container,
						): Void;

					}

				}

				/** Zstd */
				namespace Zstd {

					/** 容器 */
					class Container {

						private _Tool_Data_Compress_Zstd_Container;

						// ----------------

						static default(): Container;

						static copy(it: Container): Container;

						// ----------------

						static Value: 'frame';

						static value(it: typeof Container.Value): Container;

						get value(): typeof Container.Value;

						set value(it: typeof Container.Value);

					}

					/** 压缩 */
					namespace Compress {

						/**
						 * 压缩
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param container 容器
						 * @param level 压缩级别
						 */
						function process(
							raw: InputBinaryStreamView,
							ripe: OutputBinaryStreamView,
							container: Container,
							level: Integer,
						): Void;

						/**
						 * 计算成品数据尺寸上限
						 * @param raw_size 原始数据尺寸
						 * @param ripe_size_bound 成品数据尺寸上限
						 * @param container 容器
						 */
						function estimate(
							raw_size: Size,
							ripe_size_bound: Size,
							container: Container,
						): Void;

					}

					/** 解压 */
					namespace Uncompress {

						/**
						 * 解压
						 * @param raw 原始数据
						 * @param ripe 成品数据
						 * @param container 容器
						 */
						function process(
							raw: OutputBinaryStreamView,
							ripe: InputBinaryStreamView,
							container: Container,
						): Void;

					}

				}

			}

			/** 差异 */
			namespace Differentiation {

				/** Vcdiff */
				namespace Vcdiff {

					/** 编码 */
					namespace Encode {

						/**
						 * 编码
						 * @param before 变动前数据
						 * @param after 变动后数据
						 * @param patch 补丁数据
						 * @param interleaved 使用交叉模式生成差异数据
						 */
						function process(
							before: InputBinaryStreamView,
							after: InputBinaryStreamView,
							patch: OutputBinaryStreamView,
							interleaved: Boolean,
						): Void;

					}

					/** 解码 */
					namespace Decode {

						/**
						 * 解码
						 * @param before 变动前数据
						 * @param after 变动后数据
						 * @param patch 补丁数据
						 * @param maximum_window_size 最大窗口尺寸，最大为 2^31 - 1
						 */
						function process(
							before: InputBinaryStreamView,
							after: OutputBinaryStreamView,
							patch: InputBinaryStreamView,
							maximum_window_size: Integer,
						): Void;

					}

				}

			}

			/** 序列化 */
			namespace Serialization {

				/** Json */
				namespace Json {

					/** 编码 */
					namespace Encode {

						/**
						 * 编码
						 * @param data 数据
						 * @param value 值
						 * @param disable_array_trailing_comma 禁用数组尾随逗号
						 * @param disable_array_line_breaking 禁用数组换行
						 * @param disable_object_trailing_comma 禁用对象尾随逗号
						 * @param disable_object_line_breaking 禁用对象换行
						 */
						function process(
							data: OutputStringStreamView,
							value: Notation.Json.Value,
							disable_array_trailing_comma: Boolean,
							disable_array_line_breaking: Boolean,
							disable_object_trailing_comma: Boolean,
							disable_object_line_breaking: Boolean,
						): Void;

					}

					/** 解码 */
					namespace Decode {

						/**
						 * 解码
						 * @param data 数据
						 * @param value 值
						 * @param buffer 缓冲区
						 */
						function process(
							data: InputStringStreamView,
							value: Notation.Json.Value,
							buffer: OutputStringStreamView,
						): Void;

					}

				}

				/** Xml */
				namespace Xml {

					/** 编码 */
					namespace Encode {

						/**
						 * 编码
						 * @param data 数据
						 * @param value 值
						 */
						function process(
							data: String,
							value: Notation.Xml.Node,
						): Void;

					}

					/** 解码 */
					namespace Decode {

						/**
						 * 解码
						 * @param data 数据
						 * @param value 值
						 */
						function process(
							data: String,
							value: Notation.Xml.Node,
						): Void;

					}

				}

			}

		}

		/** 纹理 */
		namespace Texture {

			/** 变换 */
			namespace Transformation {

				/** 填充 */
				namespace Filling {

					/** 编码 */
					namespace Encode {

						/**
						 * 编码
						 * @param raw 原始图像
						 * @param ripe 成品图像
						 * @param fill_red 填充R
						 * @param fill_green 填充G
						 * @param fill_blue 填充B
						 * @param fill_alpha 填充A
						 */
						function process(
							raw: Image.ConstantImageView,
							ripe: Image.VariableImageView,
							fill_red: Image.ColorOptional,
							fill_green: Image.ColorOptional,
							fill_blue: Image.ColorOptional,
							fill_alpha: Image.ColorOptional,
						): Void;

					}

				}

				/** 翻转 */
				namespace Flipping {

					/** 编码 */
					namespace Encode {

						/**
						 * 编码
						 * @param raw 原始图像
						 * @param ripe 成品图像
						 * @param flip_horizontal 水平翻转
						 * @param flip_vertical 垂直翻转
						 */
						function process(
							raw: Image.ConstantImageView,
							ripe: Image.VariableImageView,
							flip_horizontal: Boolean,
							flip_vertical: Boolean,
						): Void;

					}

				}

				/** 旋转 */
				namespace Rotating {

					/** 编码 */
					namespace Encode {

						/**
						 * 编码
						 * @param raw 原始图像
						 * @param ripe 成品图像
						 * @param rotate_90 90度旋转
						 * @param rotate_180 180度旋转
						 */
						function process(
							raw: Image.ConstantImageView,
							ripe: Image.VariableImageView,
							rotate_90: Boolean,
							rotate_180: Boolean,
						): Void;

					}

				}

				/** 缩放 */
				namespace Scaling {

					/** 编码 */
					namespace Encode {

						/**
						 * 编码
						 * @param raw 原始图像
						 * @param ripe 成品图像
						 */
						function process(
							raw: Image.ConstantImageView,
							ripe: Image.VariableImageView,
						): Void;

					}

				}

				/** 分块 */
				namespace Tiling {

					/** 编码 */
					namespace Encode {

						/**
						 * 编码
						 * @param raw 原始图像
						 * @param ripe 成品图像
						 * @param tile_size 区块大小
						 */
						function process(
							raw: Image.ConstantImageView,
							ripe: Image.VariableImageView,
							tile_size: Image.ImageSize,
						): Void;

					}

					/** 解码 */
					namespace Decode {

						/**
						 * 解码
						 * @param raw 原始图像
						 * @param ripe 成品图像
						 * @param tile_size 区块大小
						 */
						function process(
							raw: Image.VariableImageView,
							ripe: Image.ConstantImageView,
							tile_size: Image.ImageSize,
						): Void;

					}

				}

				/** 交织 */
				namespace Interleaving {

					/** 编码 */
					namespace Encode {

						/**
						 * 编码
						 * @param raw 原始图像
						 * @param ripe 成品图像
						 */
						function process(
							raw: Image.ConstantImageView,
							ripe: Image.VariableImageView,
						): Void;

					}

					/** 解码 */
					namespace Decode {

						/**
						 * 解码
						 * @param raw 原始图像
						 * @param ripe 成品图像
						 */
						function process(
							raw: Image.VariableImageView,
							ripe: Image.ConstantImageView,
						): Void;

					}

				}

				/** 预乘 */
				namespace Premultiplying {

					/** 编码 */
					namespace Encode {

						/**
						 * 编码
						 * @param raw 原始图像
						 * @param ripe 成品图像
						 */
						function process(
							raw: Image.ConstantImageView,
							ripe: Image.VariableImageView,
						): Void;

					}

					/** 解码 */
					namespace Decode {

						/**
						 * 解码
						 * @param raw 原始图像
						 * @param ripe 成品图像
						 */
						function process(
							raw: Image.VariableImageView,
							ripe: Image.ConstantImageView,
						): Void;

					}

				}

			}

			/** 编码 */
			namespace Encoding {

				/** 通道 */
				class Channel {

					private _Tool_Texture_Encoding_Channel;

					// ----------------

					static default(): Channel;

					static copy(it: Channel): Channel;

					// ----------------

					static Value: 'minimum' | 'maximum' | 'red' | 'green' | 'blue' | 'alpha' | 'luminance';

					static value(it: typeof Channel.Value): Channel;

					get value(): typeof Channel.Value;

					set value(it: typeof Channel.Value);

				}

				/** 格式 */
				class Format {

					private _Tool_Texture_Encoding_Format;

					// ----------------

					static default(): Format;

					static copy(it: Format): Format;

					// ----------------

					static Value: {
						endian: boolean;
						channel: Array<[typeof Channel.Value, bigint]>;
					};

					static value(it: typeof Format.Value): Format;

					get value(): typeof Format.Value;

					set value(it: typeof Format.Value);

				}

				/** 编码 */
				namespace Encode {

					/**
					 * 编码
					 * @param data 数据
					 * @param image 图像
					 * @param format 格式
					 */
					function process(
						data: OutputBinaryStreamView,
						image: Image.ConstantImageView,
						format: Format,
					): Void;

				}

				/** 解码 */
				namespace Decode {

					/**
					 * 解码
					 * @param data 数据
					 * @param image 图像
					 * @param format 格式
					 */
					function process(
						data: InputBinaryStreamView,
						image: Image.VariableImageView,
						format: Format,
					): Void;

				}

			}

			/** 压缩 */
			namespace Compression {

				/** Dxtc */
				namespace Dxtc {

					/** 代际 */
					class Generation {

						private _Tool_Texture_Compression_Dxtc_Generation;

						// ----------------

						static default(): Generation;

						static copy(it: Generation): Generation;

						// ----------------

						static Value: 'v1' | 'v3' | 'v5';

						static value(it: typeof Generation.Value): Generation;

						get value(): typeof Generation.Value;

						set value(it: typeof Generation.Value);

					}

					/** 压缩 */
					namespace Compress {

						/**
						 * 压缩
						 * @param data 数据
						 * @param image 图像
						 * @param generation 代际
						 * @param block_size 区块大小
						 * @param with_alpha 是否包含A
						 */
						function process(
							data: OutputBinaryStreamView,
							image: Image.ConstantImageView,
							generation: Generation,
							block_size: Image.ImageSize,
							with_alpha: Boolean,
						): Void;

					}

					/** 解压 */
					namespace Uncompress {

						/**
						 * 解压
						 * @param data 数据
						 * @param image 图像
						 * @param generation 代际
						 * @param block_size 区块大小
						 * @param with_alpha 是否包含A
						 */
						function process(
							data: InputBinaryStreamView,
							image: Image.VariableImageView,
							generation: Generation,
							block_size: Image.ImageSize,
							with_alpha: Boolean,
						): Void;

					}

				}

				/** Pvrtc */
				namespace Pvrtc {

					/** 代际 */
					class Generation {

						private _Tool_Texture_Compression_Pvrtc_Generation;

						// ----------------

						static default(): Generation;

						static copy(it: Generation): Generation;

						// ----------------

						static Value: 'v1';

						static value(it: typeof Generation.Value): Generation;

						get value(): typeof Generation.Value;

						set value(it: typeof Generation.Value);

					}

					/** 压缩 */
					namespace Compress {

						/**
						 * 压缩
						 * @param data 数据
						 * @param image 图像
						 * @param generation 代际
						 * @param block_size 区块大小
						 * @param use_bpp4 是否使用4bpp而非2bpp
						 * @param with_alpha 是否包含A
						 */
						function process(
							data: OutputBinaryStreamView,
							image: Image.ConstantImageView,
							generation: Generation,
							block_size: Image.ImageSize,
							use_bpp4: Boolean,
							with_alpha: Boolean,
						): Void;

					}

					/** 解压 */
					namespace Uncompress {

						/**
						 * 解压
						 * @param data 数据
						 * @param image 图像
						 * @param generation 代际
						 * @param block_size 区块大小
						 * @param use_bpp4 是否使用4bpp而非2bpp
						 * @param with_alpha 是否包含A
						 */
						function process(
							data: InputBinaryStreamView,
							image: Image.VariableImageView,
							generation: Generation,
							block_size: Image.ImageSize,
							use_bpp4: Boolean,
							with_alpha: Boolean,
						): Void;

					}

				}

				/** Etc */
				namespace Etc {

					/** 代际 */
					class Generation {

						private _Tool_Texture_Compression_Etc_Generation;

						// ----------------

						static default(): Generation;

						static copy(it: Generation): Generation;

						// ----------------

						static Value: 'v1' | 'v2' | 'eac';

						static value(it: typeof Generation.Value): Generation;

						get value(): typeof Generation.Value;

						set value(it: typeof Generation.Value);

					}

					/** 压缩 */
					namespace Compress {

						/**
						 * 压缩
						 * @param data 数据
						 * @param image 图像
						 * @param generation 代际
						 * @param block_size 区块大小
						 * @param with_alpha_eac Etc2模式下，是否以Eac的方式编码A
						 * @param with_green_eac Eac模式下，是否包含G
						 */
						function process(
							data: OutputBinaryStreamView,
							image: Image.ConstantImageView,
							generation: Generation,
							block_size: Image.ImageSize,
							with_alpha_eac: Boolean,
							with_green_eac: Boolean,
						): Void;

					}

					/** 解压 */
					namespace Uncompress {

						/**
						 * 解压
						 * @param data 数据
						 * @param image 图像
						 * @param generation 代际
						 * @param block_size 区块大小
						 * @param with_alpha_eac Etc2模式下，是否以Eac的方式编码A
						 * @param with_green_eac Eac模式下，是否包含G
						 */
						function process(
							data: InputBinaryStreamView,
							image: Image.VariableImageView,
							generation: Generation,
							block_size: Image.ImageSize,
							with_alpha_eac: Boolean,
							with_green_eac: Boolean,
						): Void;

					}

				}

				/** Astc */
				namespace Astc {

					/** 代际 */
					class Generation {

						private _Tool_Texture_Compression_Astc_Generation;

						// ----------------

						static default(): Generation;

						static copy(it: Generation): Generation;

						// ----------------

						static Value: 'v0';

						static value(it: typeof Generation.Value): Generation;

						get value(): typeof Generation.Value;

						set value(it: typeof Generation.Value);

					}

					/** 压缩 */
					namespace Compress {

						/**
						 * 压缩
						 * @param data 数据
						 * @param image 图像
						 * @param generation 代际
						 * @param block_size 区块大小
						 * @param quality 压缩质量
						 */
						function process(
							data: OutputBinaryStreamView,
							image: Image.ConstantImageView,
							generation: Generation,
							block_size: Image.ImageSize,
							quality: Integer,
						): Void;

					}

					/** 解压 */
					namespace Uncompress {

						/**
						 * 解压
						 * @param data 数据
						 * @param image 图像
						 * @param generation 代际
						 * @param block_size 区块大小
						 */
						function process(
							data: InputBinaryStreamView,
							image: Image.VariableImageView,
							generation: Generation,
							block_size: Image.ImageSize,
						): Void;

					}

				}

			}

			/** 文件 */
			namespace Conversion {

				/** Png */
				namespace Png {

					/** 编码 */
					namespace Encode {

						/**
						 * 编码
						 * @param data 数据
						 * @param image 图像
						 */
						function process(
							data: OutputBinaryStreamView,
							image: Image.ConstantImageView,
						): Void;

					}

					/** 解码 */
					namespace Decode {

						/**
						 * 解码
						 * @param data 数据
						 * @param image 图像
						 */
						function process(
							data: InputBinaryStreamView,
							image: Image.VariableImageView,
						): Void;

						/**
						 * 计算图像尺寸
						 * @param data 数据
						 * @param image_size 图像尺寸
						 */
						function estimate(
							data: InputBinaryStreamView,
							image_size: Image.ImageSize,
						): Void;

					}

				}

			}

		}

		/** Wwise */
		namespace Wwise {

			/** SoundBank */
			namespace SoundBank {

				/** 版本 */
				class Version {

					private _Tool_Wwise_SoundBank_Version;

					// ----------------

					static default(): Version;

					static copy(it: Version): Version;

					// ----------------

					static Value: {
						number: 72n | 88n | 112n | 113n | 118n | 120n | 125n | 128n | 132n | 134n | 135n | 140n | 145n | 150n;
					};

					static value(it: typeof Version.Value): Version;

					get value(): typeof Version.Value;

					set value(it: typeof Version.Value);

				}

				/** 定义 */
				namespace Definition {

					namespace JS_N {

						/** 声音库 */
						type SoundBank = {
							/** 标识符 */
							identifier: bigint;
							/** BNK头扩展数据 */
							header_expand: string;
						};

					}

					/** 声音库 */
					class SoundBank {

						private _Tool_Wwise_SoundBank_Definition_SoundBank;

						// ----------------

						static default(): SoundBank;

						static copy(it: SoundBank): SoundBank;

						// ----------------

						static json(it: Notation.Json.Value<JS_N.SoundBank>, version: Version): SoundBank;

						get_json(version: Version): Notation.Json.Value<JS_N.SoundBank>;

						set_json(it: Notation.Json.Value<JS_N.SoundBank>, version: Version): Void;

					}

				}

				/** 编码 */
				namespace Encode {

					/**
					 * 编码
					 * @param data 数据
					 * @param definition 定义
					 * @param embedded_media_directory 内嵌媒体目录
					 * @param version 版本
					 */
					function process(
						data: OutputBinaryStreamView,
						definition: Definition.SoundBank,
						embedded_media_directory: Path,
						version: Version,
					): Void;

				}

				/** 解码 */
				namespace Decode {

					/**
					 * 解码
					 * @param data 数据
					 * @param definition 定义
					 * @param embedded_media_directory 内嵌媒体目录
					 * @param version 版本
					 */
					function process(
						data: InputBinaryStreamView,
						definition: Definition.SoundBank,
						embedded_media_directory: PathOptional,
						version: Version,
					): Void;

				}

			}

		}

		/** Marmalade */
		namespace Marmalade {

			/** Dzip */
			namespace Dzip {

				/** 版本 */
				class Version {

					private _Tool_Marmalade_Dzip_Version;

					// ----------------

					static default(): Version;

					static copy(it: Version): Version;

					// ----------------

					static Value: {
						number: 0n;
					};

					static value(it: typeof Version.Value): Version;

					get value(): typeof Version.Value;

					set value(it: typeof Version.Value);

				}

				/** 定义 */
				namespace Definition {

					namespace JS_N {

						/** 数据块 */
						type Chunk = {
							/** 标志 */
							flag: string;
						};

						/** 资源 */
						type Resource = {
							/** 路径 */
							path: string;
							/** 数据块 */
							chunk: Array<Chunk>;
						};

						/** 包 */
						type Package = {
							/** 资源 */
							resource: Array<Resource>;
						};

					}

					/** 包 */
					class Package {

						private _Tool_Marmalade_Dzip_Definition_Package;

						// ----------------

						static default(): Package;

						static copy(it: Package): Package;

						// ----------------

						static json(it: Notation.Json.Value<JS_N.Package>, version: Version): Package;

						get_json(version: Version): Notation.Json.Value<JS_N.Package>;

						set_json(it: Notation.Json.Value<JS_N.Package>, version: Version): Void;

					}

				}

				/** 打包 */
				namespace Pack {

					/**
					 * 打包
					 * @param data 数据
					 * @param definition 定义
					 * @param resource_directory 资源目录
					 * @param version 版本
					 */
					function process(
						data: OutputBinaryStreamView,
						definition: Definition.Package,
						resource_directory: Path,
						version: Version,
					): Void;

				}

				/** 解包 */
				namespace Unpack {

					/**
					 * 解包
					 * @param data 数据
					 * @param definition 定义
					 * @param resource_directory 资源目录
					 * @param version 版本
					 */
					function process(
						data: InputBinaryStreamView,
						definition: Definition.Package,
						resource_directory: PathOptional,
						version: Version,
					): Void;

				}

			}

		}

		/** Popcap */
		namespace Popcap {

			/** Zlib */
			namespace Zlib {

				/** 版本 */
				class Version {

					private _Tool_Popcap_Zlib_Version;

					// ----------------

					static default(): Version;

					static copy(it: Version): Version;

					// ----------------

					static Value: {
						variant_64: false | true;
					};

					static value(it: typeof Version.Value): Version;

					get value(): typeof Version.Value;

					set value(it: typeof Version.Value);

				}

				/** 压缩 */
				namespace Compress {

					/**
					 * 压缩
					 * @param raw 原始数据
					 * @param ripe 成品数据
					 * @param level 压缩级别(0~9)
					 * @param window_exponent 窗口尺寸幂次(8~15)
					 * @param memory_level 内存级别(1~9)
					 * @param strategy_mode 策略模式
					 * @param version 版本
					 */
					function process(
						raw: InputBinaryStreamView,
						ripe: OutputBinaryStreamView,
						level: Integer,
						window_exponent: Integer,
						memory_level: Integer,
						strategy_mode: Data.Compression.Deflate.StrategyMode,
						version: Version,
					): Void;

					/**
					 * 计算成品数据尺寸上限
					 * @param raw_size 原始数据尺寸
					 * @param ripe_size_bound 成品数据尺寸上限
					 * @param window_exponent 窗口尺寸幂次(8~15)
					 * @param memory_level 内存级别(1~9)
					 * @param version 版本
					 */
					function estimate(
						raw_size: Size,
						ripe_size_bound: Size,
						window_exponent: Integer,
						memory_level: Integer,
						version: Version,
					): Void;

				}

				/** 解压 */
				namespace Uncompress {

					/**
					 * 解压
					 * @param raw 原始数据
					 * @param ripe 成品数据
					 * @param window_exponent 窗口尺寸幂次(8~15)
					 * @param version 版本
					 */
					function process(
						raw: OutputBinaryStreamView,
						ripe: InputBinaryStreamView,
						window_exponent: Integer,
						version: Version,
					): Void;

					/**
					 * 计算原始数据尺寸
					 * @param raw_size 原始数据尺寸
					 * @param ripe 成品数据
					 * @param version 版本
					 */
					function estimate(
						raw_size: Size,
						ripe: InputBinaryStreamView,
						version: Version,
					): Void;

				}

			}

			/** CryptData */
			namespace CryptData {

				/** 版本 */
				class Version {

					private _Tool_Popcap_CryptData_Version;

					// ----------------

					static default(): Version;

					static copy(it: Version): Version;

					// ----------------

					static Value: {
					};

					static value(it: typeof Version.Value): Version;

					get value(): typeof Version.Value;

					set value(it: typeof Version.Value);

				}

				/** 加密 */
				namespace Encrypt {

					/**
					 * 加密
					 * @param raw 原始数据
					 * @param ripe 成品数据
					 * @param limit 限度
					 * @param key 密钥
					 * @param version 版本
					 */
					function process(
						raw: InputBinaryStreamView,
						ripe: OutputBinaryStreamView,
						limit: Size,
						key: String,
						version: Version,
					): Void;

					/**
					 * 计算成品数据尺寸
					 * @param raw_size 原始数据尺寸
					 * @param ripe_size 成品数据尺寸
					 * @param limit 限度
					 * @param version 版本
					 */
					function estimate(
						raw_size: Size,
						ripe_size: Size,
						limit: Size,
						version: Version,
					): Void;

				}

				/** 解密 */
				namespace Decrypt {

					/**
					 * 解密
					 * @param raw 原始数据
					 * @param ripe 成品数据
					 * @param limit 限度
					 * @param key 密钥
					 * @param version 版本
					 */
					function process(
						raw: OutputBinaryStreamView,
						ripe: InputBinaryStreamView,
						limit: Size,
						key: String,
						version: Version,
					): Void;

					/**
					 * 计算原始数据尺寸
					 * @param raw_size 原始数据尺寸
					 * @param ripe 成品数据
					 * @param limit 限度
					 * @param version 版本
					 */
					function estimate(
						raw_size: Size,
						ripe: InputBinaryStreamView,
						limit: Size,
						version: Version,
					): Void;

				}

			}

			/** ReflectionObjectNotation */
			namespace ReflectionObjectNotation {

				/** ReflectionObjectNotation所能存储的Json值类型 */
				type JS_ValidValue = boolean | number | bigint | string | JS_ValidValue[] | {[key: string]: JS_ValidValue};

				/** 版本 */
				class Version {

					private _Tool_Popcap_ReflectionObjectNotation_Version;

					// ----------------

					static default(): Version;

					static copy(it: Version): Version;

					// ----------------

					static Value: {
						number: 1n;
						native_string_encoding_use_utf8: false | true;
					};

					static value(it: typeof Version.Value): Version;

					get value(): typeof Version.Value;

					set value(it: typeof Version.Value);

				}

				/** 编码 */
				namespace Encode {

					/**
					 * 编码
					 * @param data 数据
					 * @param definition 定义
					 * @param enable_string_index 启用字符串索引，若是，确保同一字符串只会明文编码一次，之后只使用索引值，可减少编码出的数据的尺寸
					 * @param enable_reference 启用引用转义，若是，符合RTID格式的字符串将编码为0x83系列的值单元
					 * @param version 版本
					 */
					function process(
						data: OutputBinaryStreamView,
						definition: Notation.Json.Value<JS_ValidValue>,
						enable_string_index: Boolean,
						enable_reference: Boolean,
						version: Version,
					): Void;

				}

				/** 解码 */
				namespace Decode {

					/**
					 * 解码
					 * @param data 数据
					 * @param definition 定义
					 * @param version 版本
					 */
					function process(
						data: InputBinaryStreamView,
						definition: Notation.Json.Value<JS_ValidValue>,
						version: Version,
					): Void;

				}

			}

			/** UTexture */
			namespace UTexture {

				/** 版本 */
				class Version {

					private _Tool_Popcap_UTexture_Version;

					// ----------------

					static default(): Version;

					static copy(it: Version): Version;

					// ----------------

					static Value: {
						compress_texture_data: false | true;
					};

					static value(it: typeof Version.Value): Version;

					get value(): typeof Version.Value;

					set value(it: typeof Version.Value);

				}

				/** 编码 */
				namespace Encode {

					/**
					 * 编码
					 * @param data 数据
					 * @param image 图像
					 * @param format 格式(rgba_8888, rgba_4444, rgba_5551, rgb_565)
					 * @param version 版本
					 */
					function process(
						data: OutputBinaryStreamView,
						image: Image.ConstantImageView,
						format: String,
						version: Version,
					): Void;

					/**
					 * 计算数据尺寸上限
					 * @param data_size_bound 数据尺寸上限
					 * @param image_size 图像尺寸
					 * @param format 格式(rgba_8888, rgba_4444, rgba_5551, rgb_565)
					 * @param version 版本
					 */
					function estimate(
						data_size_bound: Size,
						image_size: Image.ImageSize,
						format: String,
						version: Version,
					): Void;

				}

				/** 解码 */
				namespace Decode {

					/**
					 * 解码
					 * @param data 数据
					 * @param image 图像
					 * @param version 版本
					 */
					function process(
						data: InputBinaryStreamView,
						image: Image.VariableImageView,
						version: Version,
					): Void;

					/**
					 * 计算图像尺寸
					 * @param data 数据
					 * @param image_size 图像尺寸
					 * @param version 版本
					 */
					function estimate(
						data: InputBinaryStreamView,
						image_size: Image.ImageSize,
						version: Version,
					): Void;

				}

			}

			/** SexyTexture */
			namespace SexyTexture {

				/** 版本 */
				class Version {

					private _Tool_Popcap_SexyTexture_Version;

					// ----------------

					static default(): Version;

					static copy(it: Version): Version;

					// ----------------

					static Value: {
						number: 0n;
					};

					static value(it: typeof Version.Value): Version;

					get value(): typeof Version.Value;

					set value(it: typeof Version.Value);

				}

				/** 编码 */
				namespace Encode {

					/**
					 * 编码
					 * @param data 数据
					 * @param image 图像
					 * @param format 格式(lut_8, argb_8888, argb_4444, argb_1555, rgb_565, rgba_8888, rgba_4444, rgba_5551, xrgb_8888, la_88)
					 * @param compress_texture_data 压缩纹理数据
					 * @param version 版本
					 */
					function process(
						data: OutputBinaryStreamView,
						image: Image.ConstantImageView,
						format: String,
						compress_texture_data: Boolean,
						version: Version,
					): Void;

					/**
					 * 计算数据尺寸上限
					 * @param data_size_bound 数据尺寸上限
					 * @param image_size 图像尺寸
					 * @param format 格式(lut_8, argb_8888, argb_4444, argb_1555, rgb_565, rgba_8888, rgba_4444, rgba_5551, xrgb_8888, la_88)
					 * @param compress_texture_data 压缩纹理数据
					 * @param version 版本
					 */
					function estimate(
						data_size_bound: Size,
						image_size: Image.ImageSize,
						format: String,
						compress_texture_data: Boolean,
						version: Version,
					): Void;

				}

				/** 解码 */
				namespace Decode {

					/**
					 * 解码
					 * @param data 数据
					 * @param image 图像
					 * @param version 版本
					 */
					function process(
						data: InputBinaryStreamView,
						image: Image.VariableImageView,
						version: Version,
					): Void;

					/**
					 * 计算图像尺寸
					 * @param data 数据
					 * @param image_size 图像尺寸
					 * @param version 版本
					 */
					function estimate(
						data: InputBinaryStreamView,
						image_size: Image.ImageSize,
						version: Version,
					): Void;

				}

			}

			/** Animation */
			namespace Animation {

				/** 版本 */
				class Version {

					private _Tool_Popcap_Animation_Version;

					// ----------------

					static default(): Version;

					static copy(it: Version): Version;

					// ----------------

					static Value: {
						number: 1n | 2n | 3n | 4n | 5n | 6n;
					};

					static value(it: typeof Version.Value): Version;

					get value(): typeof Version.Value;

					set value(it: typeof Version.Value);

				}

				/** 定义 */
				namespace Definition {

					namespace JS_N {

						/** 平移，2x3变换矩阵的xy部分 */
						type TranslateTransform = [
							/** 水平偏移 */
							number,
							/** 垂直偏移 */
							number,
						];

						/** 旋转，可转换为一个矩阵 */
						type RotateTransform = [
							/** 角度 */
							number,
						];

						/** 矩阵，2x3变换矩阵除去xy的部分 */
						type MatrixTransform = [
							/** a */
							number,
							/** b */
							number,
							/** c */
							number,
							/** d */
							number,
						];

						/** 旋转与平移 */
						type RotateTranslateTransform = [...RotateTransform, ...TranslateTransform];

						/** 矩阵与平移 */
						type MatrixTranslateTransform = [...MatrixTransform, ...TranslateTransform];

						/** 变换变体 */
						type VariantTransform = TranslateTransform | RotateTranslateTransform | MatrixTranslateTransform;

						/** 颜色 */
						type Color = [
							/** 红色 */
							number,
							/** 绿色 */
							number,
							/** 蓝色 */
							number,
							/** 不透明度 */
							number,
						];

						/** 矩形 */
						type Rectangle = {
							/** 位置 */
							position: [number, number];
							/** 尺寸 */
							size: [number, number];
						};

						/** 命令 */
						type Command = [
							/** 命令 */
							string,
							/** 参数 */
							string,
						];

						/** 层移除 */
						type LayerRemove = {
							/** 索引 */
							index: bigint;
						};

						/** 层添加 */
						type LayerAppend = {
							/** 索引 */
							index: bigint;
							/** 名称 */
							name: null | string;
							/** 资源索引 */
							resource: bigint;
							/** 是否为精灵 */
							sprite: boolean;
							/** 是否为附加 */
							additive: boolean;
							/** 预加载帧数 */
							preload_frame: bigint;
							/** 时间比率 */
							time_scale: number;
						};

						/** 层变换 */
						type LayerChange = {
							/** 索引 */
							index: bigint;
							/** 变换 */
							transform: VariantTransform;
							/** 颜色 */
							color: null | Color;
							/** 精灵帧编号 */
							sprite_frame_number: null | bigint;
							/** 源矩形 */
							source_rectangle: null | Rectangle;
						};

						/** 帧 */
						type Frame = {
							/** 标签 */
							label: null | string;
							/** 停止 */
							stop: boolean;
							/** 命令 */
							command: Array<Command>;
							/** 层移除 */
							remove: Array<LayerRemove>;
							/** 层添加 */
							append: Array<LayerAppend>;
							/** 层变换 */
							change: Array<LayerChange>;
						};

						/** 工作区间 */
						type WorkArea = [
							/** 起始 */
							bigint,
							/** 持续 */
							bigint,
						];

						/** 精灵 */
						type Sprite = {
							/** 名称。版本4开始存在 */
							name?: string;
							/** 帧率。版本4开始存在 */
							frame_rate?: number;
							/** 工作区间。版本5开始存在 */
							work_area?: WorkArea;
							/** 帧 */
							frame: Array<Frame>;
						};

						/** 图像 */
						type Image = {
							/** 名称 */
							name: string;
							/** 尺寸。版本4开始存在 */
							size?: [bigint, bigint];
							/** 变换。版本1中为RotateTranslateTransform，版本2开始为MatrixTranslateTransform */
							transform: RotateTranslateTransform | MatrixTranslateTransform;
						};

						/** 动画 */
						type Animation = {
							/** 帧率 */
							frame_rate: bigint;
							/** 位置 */
							position: [number, number];
							/** 尺寸 */
							size: [number, number];
							/** 图像 */
							image: Array<Image>;
							/** 精灵 */
							sprite: Array<Sprite>;
							/** 主精灵。版本4开始为可选项 */
							main_sprite: null | Sprite;
						};

					}

					/** 动画 */
					class Animation {

						private _Tool_Popcap_Animation_Definition_Animation;

						// ----------------

						static default(): Animation;

						static copy(it: Animation): Animation;

						// ----------------

						static json(it: Notation.Json.Value<JS_N.Animation>, version: Version): Animation;

						get_json(version: Version): Notation.Json.Value<JS_N.Animation>;

						set_json(it: Notation.Json.Value<JS_N.Animation>, version: Version): Void;

					}

				}

				/** 编码 */
				namespace Encode {

					/**
					 * 编码
					 * @param data 数据
					 * @param definition 定义
					 * @param version 版本
					 */
					function process(
						data: OutputBinaryStreamView,
						definition: Definition.Animation,
						version: Version,
					): Void;

				}

				/** 解码 */
				namespace Decode {

					/**
					 * 解码
					 * @param data 数据
					 * @param definition 定义
					 * @param version 版本
					 */
					function process(
						data: InputBinaryStreamView,
						definition: Definition.Animation,
						version: Version,
					): Void;

				}

			}

			/** ReAnimation */
			namespace ReAnimation {

				/** 版本 */
				class Version {

					private _Tool_Popcap_ReAnimation_Version;

					// ----------------

					static default(): Version;

					static copy(it: Version): Version;

					// ----------------

					static Value: {
						platform: 'desktop' | 'mobile' | 'television';
						variant_64: false | true;
					};

					static value(it: typeof Version.Value): Version;

					get value(): typeof Version.Value;

					set value(it: typeof Version.Value);

				}

				/** 定义 */
				namespace Definition {

					namespace JS_N {

						/** 变换 */
						type Transform = {
						};

						/** 轨迹 */
						type Track = {
							/** 名称 */
							name: string;
							/** 变换。版本4开始存在 */
							transform: Array<Transform>;
						};

						/** 动画 */
						type Animation = {
							/** 帧率 */
							frame_rate: number;
							/** 轨迹 */
							track: Array<Track>;
						};

					}

					/** 动画 */
					class Animation {

						private _Tool_Popcap_ReAnimation_Definition_Animation;

						// ----------------

						static default(): Animation;

						static copy(it: Animation): Animation;

						// ----------------

						static json(it: Notation.Json.Value<JS_N.Animation>, version: Version): Animation;

						get_json(version: Version): Notation.Json.Value<JS_N.Animation>;

						set_json(it: Notation.Json.Value<JS_N.Animation>, version: Version): Void;

					}

				}

				/** 编码 */
				namespace Encode {

					/**
					 * 编码
					 * @param data 数据
					 * @param definition 定义
					 * @param version 版本
					 */
					function process(
						data: OutputBinaryStreamView,
						definition: Definition.Animation,
						version: Version,
					): Void;

				}

				/** 解码 */
				namespace Decode {

					/**
					 * 解码
					 * @param data 数据
					 * @param definition 定义
					 * @param version 版本
					 */
					function process(
						data: InputBinaryStreamView,
						definition: Definition.Animation,
						version: Version,
					): Void;

				}

			}

			/** Particle */
			namespace Particle {

				/** 版本 */
				class Version {

					private _Tool_Popcap_Particle_Version;

					// ----------------

					static default(): Version;

					static copy(it: Version): Version;

					// ----------------

					static Value: {
						platform: 'desktop' | 'mobile' | 'television';
						variant_64: false | true;
					};

					static value(it: typeof Version.Value): Version;

					get value(): typeof Version.Value;

					set value(it: typeof Version.Value);

				}

				/** 定义 */
				namespace Definition {

					namespace JS_N {

					}

					/** 粒子 */
					class Particle {

						private _Tool_Popcap_Particle_Definition_Particle;

						// ----------------

						static default(): Particle;

						static copy(it: Particle): Particle;

						// ----------------

						static json(it: Notation.Json.Value<undefined>, version: Version): Particle;

						get_json(version: Version): Notation.Json.Value<undefined>;

						set_json(it: Notation.Json.Value<undefined>, version: Version): Void;

					}

				}

				/** 编码 */
				namespace Encode {

					/**
					 * 编码
					 * @param data 数据
					 * @param definition 定义
					 * @param version 版本
					 */
					function process(
						data: OutputBinaryStreamView,
						definition: Definition.Particle,
						version: Version,
					): Void;

				}

				/** 解码 */
				namespace Decode {

					/**
					 * 解码
					 * @param data 数据
					 * @param definition 定义
					 * @param version 版本
					 */
					function process(
						data: InputBinaryStreamView,
						definition: Definition.Particle,
						version: Version,
					): Void;

				}

			}

			/** Trail */
			namespace Trail {

				/** 版本 */
				class Version {

					private _Tool_Popcap_Trail_Version;

					// ----------------

					static default(): Version;

					static copy(it: Version): Version;

					// ----------------

					static Value: {
						platform: 'desktop' | 'mobile' | 'television';
						variant_64: false | true;
					};

					static value(it: typeof Version.Value): Version;

					get value(): typeof Version.Value;

					set value(it: typeof Version.Value);

				}

				/** 定义 */
				namespace Definition {

					namespace JS_N {

					}

					/** 拖尾 */
					class Trail {

						private _Tool_Popcap_Trail_Definition_Trail;

						// ----------------

						static default(): Trail;

						static copy(it: Trail): Trail;

						// ----------------

						static json(it: Notation.Json.Value<undefined>, version: Version): Trail;

						get_json(version: Version): Notation.Json.Value<undefined>;

						set_json(it: Notation.Json.Value<undefined>, version: Version): Void;

					}

				}

				/** 编码 */
				namespace Encode {

					/**
					 * 编码
					 * @param data 数据
					 * @param definition 定义
					 * @param version 版本
					 */
					function process(
						data: OutputBinaryStreamView,
						definition: Definition.Trail,
						version: Version,
					): Void;

				}

				/** 解码 */
				namespace Decode {

					/**
					 * 解码
					 * @param data 数据
					 * @param definition 定义
					 * @param version 版本
					 */
					function process(
						data: InputBinaryStreamView,
						definition: Definition.Trail,
						version: Version,
					): Void;

				}

			}

			/** RenderEffect */
			namespace RenderEffect {

				/** 版本 */
				class Version {

					private _Tool_Popcap_RenderEffect_Version;

					// ----------------

					static default(): Version;

					static copy(it: Version): Version;

					// ----------------

					static Value: {
						number: 1n;
						variant: 1n | 2n | 3n;
					};

					static value(it: typeof Version.Value): Version;

					get value(): typeof Version.Value;

					set value(it: typeof Version.Value);

				}

				/** 定义 */
				namespace Definition {

					namespace JS_N {

					}

					/** 效果 */
					class Effect {

						private _Tool_Popcap_RenderEffect_Definition_Effect;

						// ----------------

						static default(): Effect;

						static copy(it: Effect): Effect;

						// ----------------

						static json(it: Notation.Json.Value<undefined>, version: Version): Effect;

						get_json(version: Version): Notation.Json.Value<undefined>;

						set_json(it: Notation.Json.Value<undefined>, version: Version): Void;

					}

				}

				/** 编码 */
				namespace Encode {

					/**
					 * 编码
					 * @param data 数据
					 * @param definition 定义
					 * @param version 版本
					 */
					function process(
						data: OutputBinaryStreamView,
						definition: Definition.Effect,
						version: Version,
					): Void;

				}

				/** 解码 */
				namespace Decode {

					/**
					 * 解码
					 * @param data 数据
					 * @param definition 定义
					 * @param version 版本
					 */
					function process(
						data: InputBinaryStreamView,
						definition: Definition.Effect,
						version: Version,
					): Void;

				}

			}

			/** ParticleEffect */
			namespace ParticleEffect {

				/** 版本 */
				class Version {

					private _Tool_Popcap_ParticleEffect_Version;

					// ----------------

					static default(): Version;

					static copy(it: Version): Version;

					// ----------------

					static Value: {
						number: 1n;
					};

					static value(it: typeof Version.Value): Version;

					get value(): typeof Version.Value;

					set value(it: typeof Version.Value);

				}

				/** 定义 */
				namespace Definition {

					namespace JS_N {

					}

					/** 效果 */
					class Effect {

						private _Tool_Popcap_ParticleEffect_Definition_Effect;

						// ----------------

						static default(): Effect;

						static copy(it: Effect): Effect;

						// ----------------

						static json(it: Notation.Json.Value<undefined>, version: Version): Effect;

						get_json(version: Version): Notation.Json.Value<undefined>;

						set_json(it: Notation.Json.Value<undefined>, version: Version): Void;

					}

				}

				/** 编码 */
				namespace Encode {

					/**
					 * 编码
					 * @param data 数据
					 * @param definition 定义
					 * @param version 版本
					 */
					function process(
						data: OutputBinaryStreamView,
						definition: Definition.Effect,
						version: Version,
					): Void;

				}

				/** 解码 */
				namespace Decode {

					/**
					 * 解码
					 * @param data 数据
					 * @param definition 定义
					 * @param version 版本
					 */
					function process(
						data: InputBinaryStreamView,
						definition: Definition.Effect,
						version: Version,
					): Void;

				}

			}

			/** CharacterFontWidget2 */
			namespace CharacterFontWidget2 {

				/** 版本 */
				class Version {

					private _Tool_Popcap_CharacterFontWidget2_Version;

					// ----------------

					static default(): Version;

					static copy(it: Version): Version;

					// ----------------

					static Value: {
					};

					static value(it: typeof Version.Value): Version;

					get value(): typeof Version.Value;

					set value(it: typeof Version.Value);

				}

				/** 定义 */
				namespace Definition {

					namespace JS_N {

					}

					/** 字体部件 */
					class FontWidget {

						private _Tool_Popcap_CharacterFontWidget2_Definition_FontWidget;

						// ----------------

						static default(): FontWidget;

						static copy(it: FontWidget): FontWidget;

						// ----------------

						static json(it: Notation.Json.Value<undefined>, version: Version): FontWidget;

						get_json(version: Version): Notation.Json.Value<undefined>;

						set_json(it: Notation.Json.Value<undefined>, version: Version): Void;

					}

				}

				/** 编码 */
				namespace Encode {

					/**
					 * 编码
					 * @param data 数据
					 * @param definition 定义
					 * @param version 版本
					 */
					function process(
						data: OutputBinaryStreamView,
						definition: Definition.FontWidget,
						version: Version,
					): Void;

				}

				/** 解码 */
				namespace Decode {

					/**
					 * 解码
					 * @param data 数据
					 * @param definition 定义
					 * @param version 版本
					 */
					function process(
						data: InputBinaryStreamView,
						definition: Definition.FontWidget,
						version: Version,
					): Void;

				}

			}

			/** Package */
			namespace Package {

				/** 版本 */
				class Version {

					private _Tool_Popcap_Package_Version;

					// ----------------

					static default(): Version;

					static copy(it: Version): Version;

					// ----------------

					static Value: {
						number: 0n;
						compress_resource_data: false | true;
						platform?: 'generic' | 'ps3' | 'xbox_360';
					};

					static value(it: typeof Version.Value): Version;

					get value(): typeof Version.Value;

					set value(it: typeof Version.Value);

				}

				/** 定义 */
				namespace Definition {

					namespace JS_N {

						/** 资源 */
						type Resource = {
							/** 路径 */
							path: string;
							/** 时间 */
							time: bigint;
							/** PS3 单个资源是否压缩 */
							compress?: boolean;
						};

						/** 包 */
						type Package = {
							/** 资源 */
							resource: Array<Resource>;
							/** Xbox 360 外层信息，裸包为 null */
							xctd?: null | {
								header_word: bigint;
								config_high: bigint;
							};
						};

					}

					/** 包 */
					class Package {

						private _Tool_Popcap_Package_Definition_Package;

						// ----------------

						static default(): Package;

						static copy(it: Package): Package;

						// ----------------

						static json(it: Notation.Json.Value<JS_N.Package>, version: Version): Package;

						get_json(version: Version): Notation.Json.Value<JS_N.Package>;

						set_json(it: Notation.Json.Value<JS_N.Package>, version: Version): Void;

					}

				}

				/** 打包 */
				namespace Pack {

					/**
					 * 打包
					 * @param data 数据
					 * @param definition 定义
					 * @param resource_directory 资源目录
					 * @param version 版本
					 */
					function process(
						data: OutputBinaryStreamView,
						definition: Definition.Package,
						resource_directory: Path,
						version: Version,
					): Void;

				}

				/** 解包 */
				namespace Unpack {

					/**
					 * 解包
					 * @param data 数据
					 * @param definition 定义
					 * @param resource_directory 资源目录
					 * @param version 版本
					 */
					function process(
						data: InputBinaryStreamView,
						definition: Definition.Package,
						resource_directory: PathOptional,
						version: Version,
					): Void;

				}

			}

			/** ResourceStreamGroup */
			namespace ResourceStreamGroup {

				/** 版本 */
				class Version {

					private _Tool_Popcap_ResourceStreamGroup_Version;

					// ----------------

					static default(): Version;

					static copy(it: Version): Version;

					// ----------------

					static Value: {
						number: 1n | 3n | 4n;
					};

					static value(it: typeof Version.Value): Version;

					get value(): typeof Version.Value;

					set value(it: typeof Version.Value);

				}

				/** 定义 */
				namespace Definition {

					namespace JS_N {

						/**
						 * 资源类型
						 * + general 常规资源
						 * + texture 纹理资源
						 */
						type ResourceType = 'general' | 'texture';

						/** 常规资源附加 */
						type GeneralResourceAdditional = {
						};

						/** 纹理资源附加 */
						type TextureResourceAdditional = {
							/** 索引 */
							index: bigint;
							/** 尺寸 */
							size: [bigint, bigint];
						};

						/** 资源附加 */
						type ResourceAdditional = {
							type: 'general';
							value: GeneralResourceAdditional;
						} | {
							type: 'texture';
							value: TextureResourceAdditional;
						};

						/** 资源 */
						type Resource = {
							/** 路径 */
							path: string;
							/** 附加 */
							additional: ResourceAdditional;
						};

						/** 子包压缩 */
						type PacketCompression = {
							/** 以zlib压缩常规资源数据段 */
							general: boolean;
							/** 以zlib压缩纹理资源数据段 */
							texture: boolean;
						};

						/** 包 */
						type Package = {
							/** 压缩 */
							compression: PacketCompression;
							/** 资源 */
							resource: Array<Resource>;
						};

					}

					/** 包 */
					class Package {

						private _Tool_Popcap_ResourceStreamGroup_Definition_Package;

						// ----------------

						static default(): Package;

						static copy(it: Package): Package;

						// ----------------

						static json(it: Notation.Json.Value<JS_N.Package>, version: Version): Package;

						get_json(version: Version): Notation.Json.Value<JS_N.Package>;

						set_json(it: Notation.Json.Value<JS_N.Package>, version: Version): Void;

					}

				}

				/** 打包 */
				namespace Pack {

					/**
					 * 打包
					 * @param data 数据
					 * @param definition 定义
					 * @param resource_directory 资源目录
					 * @param version 版本
					 */
					function process(
						data: OutputBinaryStreamView,
						definition: Definition.Package,
						resource_directory: Path,
						version: Version,
					): Void;

				}

				/** 解包 */
				namespace Unpack {

					/**
					 * 解包
					 * @param data 数据
					 * @param definition 定义
					 * @param resource_directory 资源目录
					 * @param version 版本
					 */
					function process(
						data: InputBinaryStreamView,
						definition: Definition.Package,
						resource_directory: PathOptional,
						version: Version,
					): Void;

				}

			}

			/** ResourceStreamBundle */
			namespace ResourceStreamBundle {

				/** 版本 */
				class Version {

					private _Tool_Popcap_ResourceStreamBundle_Version;

					// ----------------

					static default(): Version;

					static copy(it: Version): Version;

					// ----------------

					static Value: {
						number: 1n | 3n | 4n;
						extended_texture_information_for_pvz2cn: 0n | 1n | 2n | 3n;
					};

					static value(it: typeof Version.Value): Version;

					get value(): typeof Version.Value;

					set value(it: typeof Version.Value);

				}

				/** 定义 */
				namespace Definition {

					namespace JS_N {

						/**
						 * 资源类型
						 * + general 常规资源
						 * + texture 纹理资源
						 */
						type ResourceType = 'general' | 'texture';

						/** 常规资源附加 */
						type GeneralResourceAdditional = {
						};

						/** 纹理资源附加 */
						type TextureResourceAdditional = {
							/** 尺寸 */
							size: [bigint, bigint];
							/** 格式 */
							format: bigint;
							/** 行字节数 */
							pitch: bigint;
							/** 附加字节数。当 version.extended_texture_information_for_pvz2cn >= 1 时存在 */
							additional_byte_count?: bigint;
							/** 缩放。当 version.extended_texture_information_for_pvz2cn >= 2 时存在 */
							scale?: bigint;
						};

						/** 资源附加 */
						type ResourceAdditional = {
							type: 'general';
							value: GeneralResourceAdditional;
						} | {
							type: 'texture';
							value: TextureResourceAdditional;
						};

						/** 资源 */
						type Resource = {
							/** 路径 */
							path: string;
							/** 附加 */
							additional: ResourceAdditional;
						};

						/** 子包压缩 */
						type PacketCompression = {
							/** 以zlib压缩常规资源数据段 */
							general: boolean;
							/** 以zlib压缩纹理资源数据段 */
							texture: boolean;
						};

						/** 子群类别 */
						type SubgroupCategory = {
							/** 分辨率 */
							resolution: null | bigint;
							/** 区域。当 version.number >= 3 时存在 */
							locale?: null | string;
						};

						/** 子群 */
						type Subgroup = {
							/** 标识符 */
							identifier: string;
							/** 类别 */
							category: SubgroupCategory;
							/** 压缩 */
							compression: PacketCompression;
							/** 资源 */
							resource: Array<Resource>;
						};

						/** 群 */
						type Group = {
							/** 标识符 */
							identifier: string;
							/** 是否为复合群 */
							composite: boolean;
							/** 子群 */
							subgroup: Array<Subgroup>;
						};

						/** 包 */
						type Package = {
							/** 群 */
							group: Array<Group>;
						};

					}

					/** 包 */
					class Package {

						private _Tool_Popcap_ResourceStreamBundle_Definition_Package;

						// ----------------

						static default(): Package;

						static copy(it: Package): Package;

						// ----------------

						static json(it: Notation.Json.Value<JS_N.Package>, version: Version): Package;

						get_json(version: Version): Notation.Json.Value<JS_N.Package>;

						set_json(it: Notation.Json.Value<JS_N.Package>, version: Version): Void;

					}

				}

				/** 详单 */
				namespace Manifest {

					namespace JS_N {
					}

					/** 包 */
					class PackageOptional {

						private _Tool_Popcap_ResourceStreamBundle_Manifest_PackageOptional;

						// ----------------

						static default(): PackageOptional;

						static copy(it: PackageOptional): PackageOptional;

						// ----------------

						static json(it: Notation.Json.Value<null>, version: Version): PackageOptional;

						get_json(version: Version): Notation.Json.Value<null>;

						set_json(it: Notation.Json.Value<null>, version: Version): Void;

					}

				}

				/** 打包 */
				namespace Pack {

					/**
					 * 打包
					 * @param data 数据
					 * @param definition 定义
					 * @param manifest 清单
					 * @param resource_directory 资源目录
					 * @param packet_file 子包文件
					 * @param new_packet_file 新生成子包文件
					 * @param version 版本
					 */
					function process(
						data: OutputBinaryStreamView,
						definition: Definition.Package,
						manifest: Manifest.PackageOptional,
						resource_directory: Path,
						packet_file: PathOptional,
						new_packet_file: PathOptional,
						version: Version,
					): Void;

				}

				/** 解包 */
				namespace Unpack {

					/**
					 * 解包
					 * @param data 数据
					 * @param definition 定义
					 * @param manifest 清单
					 * @param resource_directory 资源目录
					 * @param packet_file 子包文件
					 * @param version 版本
					 */
					function process(
						data: InputBinaryStreamView,
						definition: Definition.Package,
						manifest: Manifest.PackageOptional,
						resource_directory: PathOptional,
						packet_file: PathOptional,
						version: Version,
					): Void;

				}

			}

			/** ResourceStreamBundlePatch */
			namespace ResourceStreamBundlePatch {

				/** 版本 */
				class Version {

					private _Tool_Popcap_ResourceStreamBundlePatch_Version;

					// ----------------

					static default(): Version;

					static copy(it: Version): Version;

					// ----------------

					static Value: {
						number: 1n;
					};

					static value(it: typeof Version.Value): Version;

					get value(): typeof Version.Value;

					set value(it: typeof Version.Value);

				}

				/** 编码 */
				namespace Encode {

					/**
					 * 编码
					 * @param before 变动前数据
					 * @param after 变动后数据
					 * @param patch 补丁数据
					 * @param use_raw_packet 使用原始子包
					 * @param version 版本
					 */
					function process(
						before: InputBinaryStreamView,
						after: InputBinaryStreamView,
						patch: OutputBinaryStreamView,
						use_raw_packet: Boolean,
						version: Version,
					): Void;

				}

				/** 解码 */
				namespace Decode {

					/**
					 * 解码
					 * @param before 变动前数据
					 * @param after 变动后数据
					 * @param patch 补丁数据
					 * @param use_raw_packet 使用原始子包
					 * @param version 版本
					 */
					function process(
						before: InputBinaryStreamView,
						after: OutputBinaryStreamView,
						patch: InputBinaryStreamView,
						use_raw_packet: Boolean,
						version: Version,
					): Void;

				}

			}

		}

		/** 杂项 */
		namespace Miscellaneous {

			/** PvZ-2中国版中的加密数据 */
			namespace Pvz2cnCryptData {

				/** 加密 */
				namespace Encrypt {

					/**
					 * 加密
					 * @param raw 原始数据
					 * @param ripe 成品数据
					 * @param key 密钥
					 */
					function process(
						raw: InputBinaryStreamView,
						ripe: OutputBinaryStreamView,
						key: String,
					): Void;

					/**
					 * 计算成品数据的尺寸
					 * @param raw_size 原始数据尺寸
					 * @param ripe_size 成品数据尺寸
					 */
					function estimate(
						raw_size: Size,
						ripe_size: Size,
					): Void;

				}

				/** 解密 */
				namespace Decrypt {

					/**
					 * 解密
					 * @param raw 原始数据
					 * @param ripe 成品数据
					 * @param key 密钥
					 */
					function process(
						raw: OutputBinaryStreamView,
						ripe: InputBinaryStreamView,
						key: String,
					): Void;

					/**
					 * 计算原始数据的尺寸
					 * @param raw_size 原始数据尺寸
					 * @param ripe_size 成品数据尺寸
					 */
					function estimate(
						raw_size: Size,
						ripe_size: Size,
					): Void;

				}

			}

			/** PvZ-2中国版中的alpha调色板纹理 */
			namespace Pvz2cnAlphaPaletteTexture {

				/** 编码 */
				namespace Encode {

					/**
					 * 编码
					 * @param data 数据
					 * @param image 图像
					 * @param palette 调色板
					 */
					function process(
						data: OutputBinaryStreamView,
						image: Image.ConstantImageView,
						palette: Image.ColorList,
					): Void;

				}

				/** 解码 */
				namespace Decode {

					/**
					 * 解码
					 * @param data 数据
					 * @param image 图像
					 * @param palette 调色板
					 */
					function process(
						data: InputBinaryStreamView,
						image: Image.VariableImageView,
						palette: Image.ColorList,
					): Void;

				}

			}

		}

	}

	// ----------------

	/** 杂项 */
	namespace Miscellaneous {

		/** 线程 */
		class Thread {

			private _Miscellaneous_Thread;

			// ----------------

			static default(): Thread;

			// ----------------

			/**
			 * 判断线程是否可合并
			 * @returns 线程是否可合并
			 */
			joinable(
			): Boolean;

			// ----------------

			/**
			 * 合并线程
			 * @returns 无
			 */
			join(
			): Void;

			/**
			 * 分离线程
			 * @returns 无
			 */
			detach(
			): Void;

			// ----------------

			/**
			 * 当前线程放弃目前的执行权，以允许其他线程执行
			 * @returns 无
			 */
			static yield(
			): Void;

			/**
			 * 当前线程休眠
			 * @param duration 休眠时间，单位为毫秒
			 * @returns 无
			 */
			static sleep(
				duration: Size,
			): Void;

		}

		/** 上下文 */
		class Context {

			private _Miscellaneous_Context;

			// ----------------

			/**
			 * 执行脚本
			 * @param script 脚本
			 * @param name 名称
			 * @param is_module 是否为模块
			 * @returns 计算值
			 */
			evaluate(
				script: ConstantStringView,
				name: String,
				is_module: Boolean,
			): any;

			/**
			 * 调用回调函数，由外壳程序提供，只应在主线程中调用
			 * @param argument 参数
			 * @returns 结果
			 */
			callback(
				argument: StringList,
			): StringList;

			// ----------------

			/**
			 * 产生新的上下文，与当前上下文是兄弟关系
			 * @returns 新的上下文
			 */
			spawn(
			): Context;

			// ----------------

			/**
			 * 判断当前上下文是否繁忙，即是否通过execute函数在另一线程中执行着任务
			 * @returns 是否繁忙
			 */
			busy(
			): Boolean;

			/**
			 * 在新线程中执行函数
			 * @param thread 线程
			 * @param executor 函数
			 * @returns 无
			 */
			execute(
				thread: Thread,
				executor: () => any,
			): Void;

			// ----------------

			/**
			 * 模块加载时的主目录，默认为null，进程作用域
			 * @returns 引用变量
			 */
			query_module_home(
			): PathOptional;

		}

		// ----------------

		/**
		 * 将 BinaryView 解释为 StringView
		 * @param target 目标
		 * @returns 结果
		 */
		function cast_BinaryView_to_StringView(
			target: BinaryView,
		): StringView;

		/**
		 * 将 StringView 解释为 BinaryView
		 * @param target 目标
		 * @returns 结果
		 */
		function cast_StringView_to_BinaryView(
			target: StringView,
		): BinaryView;

		// ----------------

		/**
		 * 移动 ByteArray 所持有的内存到新的 String
		 * @param target 目标
		 * @returns 结果
		 */
		function cast_moveable_Binary_to_String(
			target: Binary,
		): String;

		/**
		 * 移动 String 所持有的内存到新的 ByteArray
		 * @param target 目标
		 * @returns 结果
		 */
		function cast_moveable_String_to_Binary(
			target: String,
		): Binary;

		// ----------------

		/**
		 * 获取 String 的内存视图为 StringView
		 * @param target 目标
		 * @returns 结果
		 */
		function cast_String_to_StringView(
			target: String,
		): StringView;

		// ----------------

		/**
		 * 通过 StringView 指向的内存构造新的字符串
		 * @param target 目标
		 * @returns 结果
		 */
		function cast_StringView_to_RawString(
			target: StringView,
		): string;

		// ----------------

		/** 主上下文 */
		const g_context: Context;

		/** 程序版本 */
		const g_version: String;

		/** 操作系统 */
		const g_system: String;

		/** 处理器架构 */
		const g_architecture: String;

	}

	// ----------------

	/** 主函数 */
	type JS_MainFunction = (
		data: {
			argument: Array<string>;
			result: undefined | Array<string>;
			exception: undefined | any;
		},
	) => void;

}

interface ImportMeta {
	name: string;
}

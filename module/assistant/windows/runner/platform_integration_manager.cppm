module;

#pragma warning(disable: 4100)

#include <ShlObj_core.h>
#include <Windows.h>
#include <appmodel.h>
#include <NotificationActivationCallback.h>
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Data.Xml.Dom.h>
#include <winrt/Windows.UI.Notifications.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/windows.applicationmodel.h>
#include <flutter/flutter_view_controller.h>
#include <flutter/method_channel.h>
#include <flutter/method_result_functions.h>
#include <flutter/standard_method_codec.h>
#include "./utils.h"
#include "./flutter_window.h"
#include "./common.hpp"

export module platform_integration_manager;

export {

	class PlatformIntegrationManager {

	private:

		std::unique_ptr<flutter::MethodChannel<flutter::EncodableValue>> m_channel;

		HWND m_window;

		DWORD m_notification_activation_callback_registration;

		winrt::com_ptr<IDropTarget> m_drag_drop_target;

	public:

		#pragma region constructor

		~PlatformIntegrationManager(
		) = default;

		// ----------------

		PlatformIntegrationManager(
		) = delete;

		PlatformIntegrationManager(
			PlatformIntegrationManager const & that
		) = delete;

		PlatformIntegrationManager(
			PlatformIntegrationManager && that
		) = delete;

		#pragma endregion

		#pragma region operator

		auto operator =(
			PlatformIntegrationManager const & that
		) -> PlatformIntegrationManager & = delete;

		auto operator =(
			PlatformIntegrationManager && that
		) -> PlatformIntegrationManager & = delete;

		#pragma endregion

	private:

		#pragma region constructor

		explicit PlatformIntegrationManager(
			std::nullptr_t placeholder
		) :
			m_channel{},
			m_window{},
			m_notification_activation_callback_registration{},
			m_drag_drop_target{} {
			return;
		}

		#pragma endregion

		#pragma region utility

		inline static constexpr auto hash_string(
			std::string_view const & string
		) -> std::uint64_t {
			auto offset = std::uint64_t{14695981039346656037ull};
			auto prime = std::uint64_t{1099511628211ull};
			auto result = offset;
			for (auto & element : string) {
				result ^= static_cast<std::uint8_t>(element);
				result *= prime;
			}
			return result;
		}

		// ----------------

		template <typename TFinalizer>
		inline static constexpr auto make_finalizer(
			TFinalizer const & finalizer
		) -> std::unique_ptr<TFinalizer, void (*)(std::add_pointer_t<TFinalizer>)> {
			return std::unique_ptr<TFinalizer, void (*)(std::add_pointer_t<TFinalizer>)>{new TFinalizer{finalizer}, [](std::add_pointer_t<TFinalizer> it) -> void {
				(*it)();
				delete it;
				return;
			}};
		}

		#pragma endregion

	public:

		#pragma region singleton

		inline static auto instance(
		) -> PlatformIntegrationManager & {
			static auto value = PlatformIntegrationManager{nullptr};
			return value;
		}

		#pragma endregion

		#pragma region exposed

		auto exposed_application_name(
		) -> std::wstring const & {
			static auto value = std::wstring{winrt::to_hstring(thiz.query_application_name())};
			return value;
		}

		#pragma endregion

		#pragma region inject

		// ReSharper disable once CppInconsistentNaming
		auto inject_wWinMain_begin(
			std::nullptr_t host,
			HINSTANCE &    with_instance,
			HINSTANCE &    with_prev,
			wchar_t * &    with_command_line,
			int &          with_show_command,
			bool &         also_exit
		) -> void {
			return thiz.execute_platform_task<void>(
				std::nullopt,
				std::function{[&] {
					also_exit = false;
					auto argument = GetCommandLineArguments();
					if (argument.size() == 1 && std::regex_search(argument.front(), std::regex{R"(^([a-z][a-z0-9\+\-\.]+):)", std::regex_constants::icase})) {
						auto window = FindWindowW(L"FLUTTER_RUNNER_WIN32_WINDOW", thiz.exposed_application_name().data());
						if (window != nullptr) {
							auto data = COPYDATASTRUCT{};
							data.dwData = k_window_data_identifier_for_link;
							data.cbData = static_cast<DWORD>(argument.front().size() * sizeof(std::string::value_type));
							data.lpData = argument.front().data();
							SendMessageW(window, WM_COPYDATA, reinterpret_cast<WPARAM>(window), reinterpret_cast<LPARAM>(&data));
							also_exit = true;
							return;
						}
					}
					OleInitialize(nullptr);
					SetProcessPreferredUILanguages(MUI_LANGUAGE_NAME, L"en-US\0\0", nullptr);
					std::locale::global(std::locale::classic());
					return;
				}}
			);
		}

		// ReSharper disable once CppInconsistentNaming
		auto inject_wWinMain_end(
			std::nullptr_t host,
			HINSTANCE &    with_instance,
			HINSTANCE &    with_prev,
			wchar_t * &    with_command_line,
			int &          with_show_command
		) -> void {
			return thiz.execute_platform_task<void>(
				std::nullopt,
				std::function{[&] {
					OleUninitialize();
					return;
				}}
			);
		}

		// ReSharper disable once CppInconsistentNaming
		auto inject_FlutterWindow_MessageHandler(
			FlutterWindow & host,
			HWND &          with_window,
			UINT const &    with_message,
			WPARAM const &  with_wparam,
			LPARAM const &  with_lparam
		) -> void {
			return thiz.execute_platform_task<void>(
				std::function{[] {
					return;
				}},
				std::function{[&] {
					if (with_message == WM_COPYDATA) {
						auto & data = *reinterpret_cast<COPYDATASTRUCT *>(with_lparam);
						if (data.dwData == k_window_data_identifier_for_link) {
							auto link = std::string{static_cast<std::string::value_type *>(data.lpData), static_cast<std::size_t>(data.cbData)};
							thiz.bring_window_to_foreground(with_window);
							thiz.execute_platform_task_switch<void>(
								false,
								true,
								[&, link = std::move(link)] {
									thiz.invoke_receive_application_link(link);
									return;
								}
							);
						}
					}
					if (with_message == k_window_message_identifier_for_foreground) {
						auto data = std::unique_ptr<std::function<void ()>>{reinterpret_cast<std::function<void ()> *>(with_lparam)};
						data->operator()();
					}
					return;
				}}
			);
		}

		// ReSharper disable once CppInconsistentNaming
		auto inject_FlutterWindow_OnCreate(
			FlutterWindow &                                   host,
			std::unique_ptr<flutter::FlutterViewController> & also_flutter_controller
		) -> void {
			return thiz.execute_platform_task<void>(
				std::nullopt,
				std::function{[&] {
					thiz.m_window = host.GetHandle();
					thiz.m_channel = std::make_unique<flutter::MethodChannel<flutter::EncodableValue>>(
						also_flutter_controller->engine()->messenger(),
						std::format("{}/PlatformIntegrationManager", thiz.query_application_identifier()),
						&flutter::StandardMethodCodec::GetInstance()
					);
					thiz.m_channel->SetMethodCallHandler(
						[&](
							flutter::MethodCall<flutter::EncodableValue> const &            call,
							std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result
						) -> void {
							thiz.execute_platform_task_switch<void>(
								false,
								true,
								std::function{[&, call_method_name = call.method_name(), call_arguments = std::move(const_cast<flutter::EncodableValue &>(*call.arguments())), result = std::shared_ptr{std::move(result)}] {
									try {
										auto & call_method = call_method_name;
										auto & call_argument = std::get<flutter::EncodableMap>(call_arguments);
										auto   call_result = thiz.handle(call_method, call_argument);
										thiz.execute_platform_task_switch<void>(
											true,
											false,
											std::function{[&, result = std::move(result), call_result = std::move(call_result)] {
												result->Success(call_result);
												return;
											}}
										).get();
									}
									catch (...) {
										auto call_exception = thiz.parse_current_exception();
										thiz.execute_platform_task_switch<void>(
											true,
											false,
											std::function{[&, result = std::move(result), call_exception = std::move(call_exception)] {
												result->Error("", call_exception);
												return;
											}}
										).get();
									}
									return;
								}}
							);
							return;
						}
					);
					thiz.register_notification_support();
					thiz.register_drag_drop_support();
					auto argument = GetCommandLineArguments();
					if (argument.size() == 1 && std::regex_search(argument.front(), std::regex{R"(^([a-z][a-z0-9\+\-\.]+):)", std::regex_constants::icase})) {
						thiz.execute_platform_task_switch<void>(
							false,
							true,
							[&, argument = std::move(argument)] {
								thiz.invoke_receive_application_link(argument.front());
								return;
							}
						);
					}
					return;
				}}
			);
		}

		// ReSharper disable once CppInconsistentNaming
		auto inject_FlutterWindow_OnDestroy(
			FlutterWindow & host
		) -> void {
			return thiz.execute_platform_task<void>(
				std::nullopt,
				std::function{[&] {
					if (thiz.m_window == nullptr) {
						return;
					}
					thiz.unregister_notification_support();
					thiz.unregister_drag_drop_support();
					thiz.m_channel = nullptr;
					thiz.m_window = nullptr;
					return;
				}}
			);
		}

		#pragma endregion

	private:

		#pragma region handle

		auto handle(
			std::string const &           method,
			flutter::EncodableMap const & argument
		) -> flutter::EncodableMap {
			auto result = flutter::EncodableMap{};
			auto get_argument = [&](std::string_view const & name) -> flutter::EncodableValue const & {
				return thiz.extract_flutter_value_map(argument, name);
			};
			auto set_result = [&](std::string_view const & name, flutter::EncodableValue && value) -> void {
				return thiz.infuse_flutter_value_map(result, name, std::move(value));
			};
			switch (hash_string(method)) {
				case hash_string("check_application_permission"): {
					auto detail = thiz.handle_check_application_permission(
						thiz.decode_flutter_value<std::string>(get_argument("name"))
					);
					set_result("state", thiz.encode_flutter_value(std::move(std::get<0>(detail))));
					break;
				}
				case hash_string("update_application_permission"): {
					auto detail = thiz.handle_update_application_permission(
						thiz.decode_flutter_value<std::string>(get_argument("name"))
					);
					break;
				}
				case hash_string("check_application_extension"): {
					auto detail = thiz.handle_check_application_extension(
						thiz.decode_flutter_value<std::string>(get_argument("name"))
					);
					set_result("state", thiz.encode_flutter_value(std::move(std::get<0>(detail))));
					break;
				}
				case hash_string("update_application_extension"): {
					auto detail = thiz.handle_update_application_extension(
						thiz.decode_flutter_value<std::string>(get_argument("name")),
						thiz.decode_flutter_value<bool>(get_argument("state"))
					);
					break;
				}
				case hash_string("query_storage_item"): {
					auto detail = thiz.handle_query_storage_item(
						thiz.decode_flutter_value<std::string>(get_argument("type"))
					);
					set_result("target", thiz.encode_flutter_value(std::move(std::get<0>(detail))));
					break;
				}
				case hash_string("reveal_storage_item"): {
					auto detail = thiz.handle_reveal_storage_item(
						thiz.decode_flutter_value<std::string>(get_argument("target"))
					);
					break;
				}
				case hash_string("pick_storage_item"): {
					auto detail = thiz.handle_pick_storage_item(
						thiz.decode_flutter_value<std::string>(get_argument("type")),
						thiz.decode_flutter_value<bool>(get_argument("multiply")),
						thiz.decode_flutter_value<std::string>(get_argument("location")),
						thiz.decode_flutter_value<std::string>(get_argument("name"))
					);
					set_result("target", thiz.encode_flutter_value(std::move(std::get<0>(detail))));
					break;
				}
				case hash_string("query_system_theme"): {
					auto detail = thiz.handle_query_system_theme(
					);
					set_result("accent", thiz.encode_flutter_value(std::move(std::get<0>(detail))));
					break;
				}
				case hash_string("push_system_notification"): {
					auto detail = thiz.handle_push_system_notification(
						thiz.decode_flutter_value<std::string>(get_argument("title")),
						thiz.decode_flutter_value<std::string>(get_argument("description"))
					);
					break;
				}
				case hash_string("query_screen_placement"): {
					auto detail = thiz.handle_query_screen_placement(
					);
					set_result("x", thiz.encode_flutter_value(std::move(std::get<0>(detail))));
					set_result("y", thiz.encode_flutter_value(std::move(std::get<1>(detail))));
					set_result("width", thiz.encode_flutter_value(std::move(std::get<2>(detail))));
					set_result("height", thiz.encode_flutter_value(std::move(std::get<3>(detail))));
					break;
				}
				case hash_string("query_window_placement"): {
					auto detail = thiz.handle_query_window_placement(
					);
					set_result("x", thiz.encode_flutter_value(std::move(std::get<0>(detail))));
					set_result("y", thiz.encode_flutter_value(std::move(std::get<1>(detail))));
					set_result("width", thiz.encode_flutter_value(std::move(std::get<2>(detail))));
					set_result("height", thiz.encode_flutter_value(std::move(std::get<3>(detail))));
					break;
				}
				case hash_string("update_window_placement"): {
					auto detail = thiz.handle_update_window_placement(
						thiz.decode_flutter_value<std::int64_t>(get_argument("x")),
						thiz.decode_flutter_value<std::int64_t>(get_argument("y")),
						thiz.decode_flutter_value<std::int64_t>(get_argument("width")),
						thiz.decode_flutter_value<std::int64_t>(get_argument("height"))
					);
					break;
				}
				case hash_string("on_windows_extract_associated_icon"): {
					auto detail = thiz.handle_on_windows_extract_associated_icon(
						thiz.decode_flutter_value<std::string>(get_argument("target"))
					);
					set_result("width", thiz.encode_flutter_value(std::move(std::get<0>(detail))));
					set_result("height", thiz.encode_flutter_value(std::move(std::get<1>(detail))));
					set_result("data", thiz.encode_flutter_value(std::move(std::get<2>(detail))));
					break;
				}
				default: throw std::runtime_error{"Exception: invalid method"};
			}
			return result;
		}

		// ----------------

		auto handle_check_application_permission(
			std::string const & name
		) -> std::tuple<bool> {
			assert_test(name == "storage" || name == "notification");
			auto state = false;
			if (name == "storage") {
				state = true;
			}
			if (name == "notification") {
				state = true;
			}
			return std::make_tuple(std::move(state));
		}

		auto handle_update_application_permission(
			std::string const & name
		) -> std::tuple<> {
			assert_test(name == "storage" || name == "notification");
			if (name == "storage") {
			}
			if (name == "notification") {
				thiz.open_external_link(std::string{"ms-settings:notifications"});
			}
			return std::make_tuple();
		}

		// ----------------

		auto handle_check_application_extension(
			std::string const & name
		) -> std::tuple<bool> {
			assert_test(name == "forwarder");
			auto state = false;
			if (name == "forwarder") {
				auto state_path_string = std::format("{}\\{}\\extension\\forwarder", thiz.query_known_folder_path(FOLDERID_RoamingAppData), thiz.query_application_identifier());
				auto state_path = std::filesystem::path{reinterpret_cast<std::u8string const &>(state_path_string)};
				auto state_exist = std::filesystem::exists(state_path);
				state = state_exist;
			}
			return std::make_tuple(std::move(state));
		}

		auto handle_update_application_extension(
			std::string const & name,
			bool const &        state
		) -> std::tuple<> {
			assert_test(name == "forwarder");
			if (name == "forwarder") {
				auto state_path_string = std::format("{}\\{}\\extension\\forwarder", thiz.query_known_folder_path(FOLDERID_RoamingAppData), thiz.query_application_identifier());
				auto state_path = std::filesystem::path{reinterpret_cast<std::u8string const &>(state_path_string)};
				auto state_exist = std::filesystem::exists(state_path);
				if (!state && state_exist) {
					std::filesystem::remove_all(state_path);
				}
				if (state && !state_exist) {
					std::filesystem::create_directories(state_path);
				}
			}
			return std::make_tuple();
		}

		// ----------------

		auto handle_query_storage_item(
			std::string const & type
		) -> std::tuple<std::string> {
			assert_test(type == "user_home" || type == "application_shared" || type == "application_persistent" || type == "application_temporary" || type == "application_cache");
			auto target = std::string{};
			if (type == "user_home") {
				target = thiz.query_known_folder_path(FOLDERID_Profile);
			}
			if (type == "application_shared") {
				target = thiz.query_known_folder_path(FOLDERID_RoamingAppData) + "\\" + thiz.query_application_identifier();
			}
			if (type == "application_persistent") {
				target = thiz.query_known_folder_path(FOLDERID_RoamingAppData) + "\\" + thiz.query_application_identifier() + "\\persistent";
			}
			if (type == "application_temporary") {
				target = thiz.query_known_folder_path(FOLDERID_RoamingAppData) + "\\" + thiz.query_application_identifier() + "\\temporary";
			}
			if (type == "application_cache") {
				target = thiz.query_known_folder_path(FOLDERID_RoamingAppData) + "\\" + thiz.query_application_identifier() + "\\cache";
			}
			return std::make_tuple(std::move(target));
		}

		auto handle_reveal_storage_item(
			std::string const & target
		) -> std::tuple<> {
			thiz.open_external_link(std::format("file://{}", target));
			return std::make_tuple();
		}

		auto handle_pick_storage_item(
			std::string const & type,
			bool const &        multiply,
			std::string const & location,
			std::string const & name
		) -> std::tuple<std::vector<std::string>> {
			assert_test(type == "load_file" || type == "load_directory" || type == "save_file");
			auto state_h = HRESULT{};
			auto location_h = winrt::to_hstring(location);
			auto name_h = winrt::to_hstring(name);
			auto window = thiz.get_current_window();
			auto dialog = winrt::com_ptr<IFileDialog>{};
			if (type == "load_file" || type == "load_directory") {
				state_h = CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(dialog.put()));
				winrt::check_hresult(state_h);
			}
			if (type == "save_file") {
				state_h = CoCreateInstance(CLSID_FileSaveDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(dialog.put()));
				winrt::check_hresult(state_h);
			}
			auto option = FILEOPENDIALOGOPTIONS{};
			option |= FOS_NOCHANGEDIR;
			option |= FOS_NODEREFERENCELINKS;
			option |= FOS_FORCESHOWHIDDEN;
			if (type == "load_file" || type == "load_directory") {
				option |= FOS_PATHMUSTEXIST;
				option |= FOS_FILEMUSTEXIST;
				if (multiply) {
					option |= FOS_ALLOWMULTISELECT;
				}
			}
			if (type == "load_directory") {
				option |= FOS_PICKFOLDERS;
			}
			if (type == "save_file") {
				option |= FOS_PATHMUSTEXIST;
				option |= FOS_OVERWRITEPROMPT;
				option |= FOS_NOREADONLYRETURN;
			}
			state_h = dialog->SetOptions(option);
			winrt::check_hresult(state_h);
			auto location_item = winrt::com_ptr<IShellItem>{};
			state_h = SHCreateItemFromParsingName(location_h.data(), nullptr, IID_PPV_ARGS(location_item.put()));
			winrt::check_hresult(state_h);
			state_h = dialog->SetFolder(location_item.get());
			winrt::check_hresult(state_h);
			if (type == "save_file") {
				state_h = dialog->SetFileName(name_h.data());
				winrt::check_hresult(state_h);
			}
			auto target = std::vector<std::string>{};
			state_h = dialog->Show(window);
			if (state_h != HRESULT_FROM_WIN32(ERROR_CANCELLED)) {
				winrt::check_hresult(state_h);
				if (type == "load_file" || type == "load_directory") {
					auto target_list = winrt::com_ptr<IShellItemArray>{};
					state_h = dialog.as<IFileOpenDialog>()->GetResults(target_list.put());
					winrt::check_hresult(state_h);
					auto target_count = DWORD{};
					state_h = target_list->GetCount(&target_count);
					winrt::check_hresult(state_h);
					for (auto target_index = DWORD{0}; target_index < target_count; ++target_index) {
						auto target_item = winrt::com_ptr<IShellItem>{};
						state_h = target_list->GetItemAt(target_index, target_item.put());
						winrt::check_hresult(state_h);
						auto target_item_path = thiz.resolve_shell_item_path(target_item);
						auto target_item_path_long = thiz.query_storage_long_path(target_item_path);
						target.emplace_back(target_item_path_long);
					}
				}
				if (type == "save_file") {
					auto target_item = winrt::com_ptr<IShellItem>{};
					state_h = dialog->GetResult(target_item.put());
					winrt::check_hresult(state_h);
					auto target_item_path = thiz.resolve_shell_item_path(target_item);
					auto target_item_parent_end = target_item_path.find_last_of("\\");
					assert_test(target_item_parent_end != std::string::npos);
					auto target_item_parent = target_item_path.substr(0, target_item_parent_end);
					auto target_item_name = target_item_path.substr(target_item_parent_end + 1);
					auto target_item_path_long = thiz.query_storage_long_path(target_item_parent) + "\\" + target_item_name;
					target.emplace_back(target_item_path_long);
				}
			}
			return std::make_tuple(std::move(target));
		}

		// ----------------

		auto handle_query_system_theme(
		) -> std::tuple<std::optional<std::int64_t>> {
			auto setting = winrt::Windows::UI::ViewManagement::UISettings{};
			auto accent_color = setting.GetColorValue(winrt::Windows::UI::ViewManagement::UIColorType::Accent);
			auto accent = std::optional<std::int64_t>{};
			accent.emplace(
				static_cast<std::int64_t>(accent_color.A << 24) |
				static_cast<std::int64_t>(accent_color.R << 16) |
				static_cast<std::int64_t>(accent_color.G << 8) |
				static_cast<std::int64_t>(accent_color.B << 0)
			);
			return std::make_tuple(std::move(accent));
		}

		// ----------------

		auto handle_push_system_notification(
			std::string const & title,
			std::string const & description
		) -> std::tuple<> {
			if (!thiz.check_application_packaged()) {
				return std::make_tuple();
			}
			auto toast = winrt::Windows::Data::Xml::Dom::XmlDocument{};
			auto xml_toast = toast.CreateElement(L"toast");
			auto xml_visual = toast.CreateElement(L"visual");
			auto xml_binding = toast.CreateElement(L"binding");
			xml_binding.SetAttribute(L"template", L"ToastGeneric");
			auto xml_text_title = toast.CreateElement(L"text");
			xml_text_title.AppendChild(toast.CreateTextNode(winrt::to_hstring(title)));
			xml_binding.AppendChild(xml_text_title);
			auto xml_text_description = toast.CreateElement(L"text");
			xml_text_description.AppendChild(toast.CreateTextNode(winrt::to_hstring(description)));
			xml_binding.AppendChild(xml_text_description);
			xml_visual.AppendChild(xml_binding);
			xml_toast.AppendChild(xml_visual);
			toast.AppendChild(xml_toast);
			auto notification = winrt::Windows::UI::Notifications::ToastNotification{toast};
			notification.ExpiresOnReboot(false);
			notification.Activated(
				[&](
					winrt::Windows::UI::Notifications::ToastNotification const & sender,
					winrt::Windows::Foundation::IInspectable const &             args
				) -> auto {
					return thiz.execute_platform_task<void>(
						std::function{[] {
							return;
						}},
						std::function{[&] {
							thiz.bring_window_to_foreground(thiz.get_current_window());
							return;
						}}
					);
				}
			);
			auto notifier = winrt::Windows::UI::Notifications::ToastNotificationManager::CreateToastNotifier();
			notifier.Show(notification);
			return std::make_tuple();
		}

		// ----------------

		auto handle_query_screen_placement(
		) -> std::tuple<std::int64_t, std::int64_t, std::int64_t, std::int64_t> {
			auto state_b = BOOL{};
			auto display_density = thiz.query_display_density();
			auto monitor = thiz.get_current_monitor();
			auto monitor_info = MONITORINFO{
				.cbSize = sizeof(MONITORINFO),
			};
			state_b = GetMonitorInfoW(monitor, &monitor_info);
			winrt::check_bool(state_b);
			auto rect = monitor_info.rcWork;
			auto x = static_cast<std::int64_t>(rect.left / display_density);
			auto y = static_cast<std::int64_t>(rect.top / display_density);
			auto width = static_cast<std::int64_t>((rect.right - rect.left) / display_density);
			auto height = static_cast<std::int64_t>((rect.bottom - rect.top) / display_density);
			return std::make_tuple(std::move(x), std::move(y), std::move(width), std::move(height));
		}

		auto handle_query_window_placement(
		) -> std::tuple<std::int64_t, std::int64_t, std::int64_t, std::int64_t> {
			auto state_b = BOOL{};
			auto window = thiz.get_current_window();
			auto display_density = thiz.query_display_density();
			auto rect = RECT{};
			state_b = GetClientRect(window, &rect);
			winrt::check_bool(state_b);
			auto point = POINT{
				.x = rect.left,
				.y = rect.top,
			};
			state_b = ClientToScreen(window, &point);
			winrt::check_bool(state_b);
			auto x = static_cast<std::int64_t>(point.x / display_density);
			auto y = static_cast<std::int64_t>(point.y / display_density);
			auto width = static_cast<std::int64_t>((rect.right - rect.left) / display_density);
			auto height = static_cast<std::int64_t>((rect.bottom - rect.top) / display_density);
			return std::make_tuple(std::move(x), std::move(y), std::move(width), std::move(height));
		}

		auto handle_update_window_placement(
			std::int64_t const & x,
			std::int64_t const & y,
			std::int64_t const & width,
			std::int64_t const & height
		) -> std::tuple<> {
			auto state_b = BOOL{};
			auto window = thiz.get_current_window();
			auto display_density = thiz.query_display_density();
			auto style = GetWindowLongW(window, GWL_STYLE);
			auto ex_style = GetWindowLongW(window, GWL_EXSTYLE);
			auto rect = RECT{
				.left = static_cast<LONG>(x * display_density),
				.top = static_cast<LONG>(y * display_density),
				.right = static_cast<LONG>((x + width) * display_density),
				.bottom = static_cast<LONG>((y + height) * display_density),
			};
			AdjustWindowRectEx(&rect, style, FALSE, ex_style);
			auto actual_x = static_cast<int>(rect.left);
			auto actual_y = static_cast<int>(rect.top);
			auto actual_width = static_cast<int>(rect.right - rect.left);
			auto actual_height = static_cast<int>(rect.bottom - rect.top);
			state_b = SetWindowPos(window, nullptr, actual_x, actual_y, actual_width, actual_height, SWP_NOZORDER);
			winrt::check_bool(state_b);
			return std::make_tuple();
		}

		// ----------------

		auto handle_on_windows_extract_associated_icon(
			std::string const & target
		) -> std::tuple<std::int64_t, std::int64_t, std::vector<std::uint8_t>> {
			auto state_b = BOOL{};
			auto state_i = int{};
			auto target_h = winrt::to_hstring(target) | std::ranges::to<std::vector<wchar_t>>();
			target_h.emplace_back(L'\0');
			auto icon_index = WORD{};
			auto icon = ExtractAssociatedIconW(nullptr, target_h.data(), &icon_index);
			winrt::check_pointer(icon);
			auto _1 = make_finalizer(
				[&] {
					DestroyIcon(icon);
				}
			);
			auto icon_info = ICONINFO{};
			state_b = GetIconInfo(icon, &icon_info);
			winrt::check_bool(state_b);
			auto _2 = make_finalizer(
				[&] {
					DeleteObject(icon_info.hbmColor);
					DeleteObject(icon_info.hbmMask);
				}
			);
			auto bitmap = BITMAP{};
			state_i = GetObjectW(icon_info.hbmColor, sizeof(bitmap), &bitmap);
			assert_test(state_i != 0);
			auto bitmap_info = BITMAPINFO{};
			bitmap_info.bmiHeader.biSize = sizeof(bitmap_info.bmiHeader);
			bitmap_info.bmiHeader.biWidth = bitmap.bmWidth;
			bitmap_info.bmiHeader.biHeight = -bitmap.bmHeight;
			bitmap_info.bmiHeader.biPlanes = 1;
			bitmap_info.bmiHeader.biBitCount = 32;
			bitmap_info.bmiHeader.biCompression = BI_RGB;
			auto device_context = GetDC(nullptr);
			winrt::check_pointer(device_context);
			auto _3 = make_finalizer(
				[&] {
					ReleaseDC(nullptr, device_context);
				}
			);
			auto width = static_cast<std::int64_t>(bitmap.bmWidth);
			auto height = static_cast<std::int64_t>(bitmap.bmHeight);
			auto data = std::vector<std::uint8_t>{};
			data.resize(static_cast<std::size_t>(bitmap.bmWidth * bitmap.bmHeight * 4));
			state_i = GetDIBits(device_context, icon_info.hbmColor, 0, bitmap.bmHeight, data.data(), &bitmap_info, DIB_RGB_COLORS);
			assert_test(state_i != 0);
			return std::make_tuple(std::move(width), std::move(height), std::move(data));
		}

		#pragma endregion

		#pragma region invoke

		auto invoke(
			std::string const &                               method,
			std::map<std::string, flutter::EncodableValue> && argument
		) -> flutter::EncodableMap {
			auto raw_argument = flutter::EncodableMap{};
			for (auto & argument_item : argument) {
				thiz.infuse_flutter_value_map(raw_argument, argument_item.first, std::move(argument_item.second));
			}
			auto raw_result_guard = std::promise<flutter::EncodableValue>();
			thiz.execute_platform_task_switch<void>(
				true,
				false,
				std::function{[&] {
					thiz.m_channel->InvokeMethod(
						method,
						std::make_unique<flutter::EncodableValue>(std::move(raw_argument)),
						std::make_unique<flutter::MethodResultFunctions<flutter::EncodableValue>>(
							[&](flutter::EncodableValue const * result) {
								raw_result_guard.set_value(*result);
								return;
							},
							[&](std::string const & error_code, std::string const & error_message, flutter::EncodableValue const * error_details) {
								raw_result_guard.set_exception(std::make_exception_ptr(std::runtime_error{std::format("{}: {}", error_code, error_message)}));
								return;
							},
							[&]() {
								raw_result_guard.set_exception(std::make_exception_ptr(std::runtime_error{std::format("unimplemented")}));
								return;
							}
						)
					);
					return;
				}}
			).get();
			auto raw_result = raw_result_guard.get_future().get();
			auto result = std::move(std::get<flutter::EncodableMap>(raw_result));
			return result;
		}

		// ----------------

		auto invoke_receive_platform_exception(
			std::string const & message
		) -> std::tuple<> {
			auto detail = thiz.invoke(
				"receive_platform_exception",
				std::map<std::string, flutter::EncodableValue>{{
					std::make_pair("message", thiz.encode_flutter_value(auto{message})),
				}}
			);
			return std::make_tuple();
		}

		// ----------------

		auto invoke_receive_application_link(
			std::string const & target
		) -> std::tuple<> {
			auto detail = thiz.invoke(
				"receive_application_link",
				std::map<std::string, flutter::EncodableValue>{{
					std::make_pair("target", thiz.encode_flutter_value(auto{target})),
				}}
			);
			return std::make_tuple();
		}

		// ----------------

		auto invoke_receive_application_drag_enter(
		) -> std::tuple<> {
			auto detail = thiz.invoke(
				"receive_application_drag_enter",
				std::map<std::string, flutter::EncodableValue>{
				}
			);
			return std::make_tuple();
		}

		auto invoke_receive_application_drag_over(
			std::int64_t const & location_x,
			std::int64_t const & location_y
		) -> std::tuple<> {
			auto detail = thiz.invoke(
				"receive_application_drag_over",
				std::map<std::string, flutter::EncodableValue>{{
					std::make_pair("location_x", thiz.encode_flutter_value(auto{location_x})),
					std::make_pair("location_y", thiz.encode_flutter_value(auto{location_y})),
				}}
			);
			return std::make_tuple();
		}

		auto invoke_receive_application_drag_leave(
		) -> std::tuple<> {
			auto detail = thiz.invoke(
				"receive_application_drag_leave",
				std::map<std::string, flutter::EncodableValue>{
				}
			);
			return std::make_tuple();
		}

		auto invoke_receive_application_drag_drop(
			std::vector<std::string> const & target
		) -> std::tuple<> {
			auto detail = thiz.invoke(
				"receive_application_drag_drop",
				std::map<std::string, flutter::EncodableValue>{{
					std::make_pair("target", thiz.encode_flutter_value(auto{target})),
				}}
			);
			return std::make_tuple();
		}

		#pragma endregion

		#pragma region support

		auto register_notification_support(
		) -> void {
			if (!thiz.check_application_packaged()) {
				return;
			}
			auto state_h = HRESULT{};
			auto rclsid = winrt::guid{"3FCD5C89-78F3-489B-88E5-37CBC3C3FC1A"};
			auto factory = winrt::make_self<NotificationActivationCallbackFactory>();
			state_h = CoRegisterClassObject(rclsid, factory.get(), CLSCTX_LOCAL_SERVER, REGCLS_MULTIPLEUSE, &thiz.m_notification_activation_callback_registration);
			winrt::check_hresult(state_h);
			return;
		}

		auto unregister_notification_support(
		) -> void {
			if (!thiz.check_application_packaged()) {
				return;
			}
			auto state_h = HRESULT{};
			state_h = CoRevokeClassObject(thiz.m_notification_activation_callback_registration);
			winrt::check_hresult(state_h);
			return;
		}

		class NotificationActivationCallback :
			public winrt::implements<NotificationActivationCallback, INotificationActivationCallback> {

		public:

			#pragma region constructor

			virtual ~NotificationActivationCallback(
			) override = default;

			// ----------------

			NotificationActivationCallback(
			) :
				winrt::implements<NotificationActivationCallback, INotificationActivationCallback>{} {
				return;
			}

			NotificationActivationCallback(
				NotificationActivationCallback const & that
			) = delete;

			NotificationActivationCallback(
				NotificationActivationCallback && that
			) = delete;

			#pragma endregion

			#pragma region operator

			auto operator =(
				NotificationActivationCallback const & that
			) -> NotificationActivationCallback & = delete;

			auto operator =(
				NotificationActivationCallback && that
			) -> NotificationActivationCallback & = delete;

			#pragma endregion

			#pragma region implement INotificationActivationCallback

			// ReSharper disable CppInconsistentNaming CppEnforceFunctionDeclarationStyle

			virtual IFACEMETHODIMP Activate(
				LPCWSTR                              appUserModelId,
				LPCWSTR                              invokedArgs,
				NOTIFICATION_USER_INPUT_DATA const * data,
				ULONG                                count
			) override {
				return S_OK;
			}

			// ReSharper restore CppInconsistentNaming CppEnforceFunctionDeclarationStyle

			#pragma endregion

		};

		class NotificationActivationCallbackFactory :
			public winrt::implements<NotificationActivationCallbackFactory, IClassFactory> {

		public:

			#pragma region constructor

			virtual ~NotificationActivationCallbackFactory(
			) override = default;

			// ----------------

			NotificationActivationCallbackFactory(
			) :
				winrt::implements<NotificationActivationCallbackFactory, IClassFactory>{} {
				return;
			}

			NotificationActivationCallbackFactory(
				NotificationActivationCallbackFactory const & that
			) = delete;

			NotificationActivationCallbackFactory(
				NotificationActivationCallbackFactory && that
			) = delete;

			#pragma endregion

			#pragma region operator

			auto operator =(
				NotificationActivationCallbackFactory const & that
			) -> NotificationActivationCallbackFactory & = delete;

			auto operator =(
				NotificationActivationCallbackFactory && that
			) -> NotificationActivationCallbackFactory & = delete;

			#pragma endregion

			#pragma region implement IClassFactory

			// ReSharper disable CppInconsistentNaming CppEnforceFunctionDeclarationStyle

			virtual IFACEMETHODIMP CreateInstance(
				IUnknown * pUnkOuter,
				REFIID     riid,
				void **    ppvObject
			) override {
				try {
					return winrt::make<NotificationActivationCallback>()->QueryInterface(riid, ppvObject);
				}
				catch (...) {
					return winrt::to_hresult();
				}
			}

			virtual IFACEMETHODIMP LockServer(
				BOOL fLock
			) override {
				return S_OK;
			}

			// ReSharper restore CppInconsistentNaming CppEnforceFunctionDeclarationStyle

			#pragma endregion

		};

		// ----------------

		auto register_drag_drop_support(
		) -> void {
			auto state_h = HRESULT{};
			auto window = thiz.get_current_window();
			thiz.m_drag_drop_target = winrt::make<DropTarget>(&thiz);
			state_h = RegisterDragDrop(window, thiz.m_drag_drop_target.get());
			winrt::check_hresult(state_h);
			return;
		}

		auto unregister_drag_drop_support(
		) -> void {
			auto state_h = HRESULT{};
			auto window = thiz.get_current_window();
			state_h = RevokeDragDrop(window);
			winrt::check_hresult(state_h);
			thiz.m_drag_drop_target = nullptr;
			return;
		}

		class DropTarget :
			public winrt::implements<DropTarget, IDropTarget> {

		private:

			std::add_pointer_t<PlatformIntegrationManager> m_host;

			winrt::com_ptr<IDropTargetHelper> m_helper;

			bool m_allow;

		public:

			#pragma region constructor

			#pragma endregion

			#pragma region constructor

			virtual ~DropTarget(
			) override = default;

			// ----------------

			DropTarget(
			) = delete;

			DropTarget(
				DropTarget const & that
			) = delete;

			DropTarget(
				DropTarget && that
			) = delete;

			// ----------------

			explicit DropTarget(
				PlatformIntegrationManager * const & host
			) :
				winrt::implements<DropTarget, IDropTarget>{},
				m_host{host},
				m_helper{},
				m_allow{false} {
				winrt::check_hresult(CoCreateInstance(CLSID_DragDropHelper, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(thiz.m_helper.put())));
				return;
			}

			#pragma endregion

			#pragma region operator

			auto operator =(
				DropTarget const & that
			) -> DropTarget & = delete;

			auto operator =(
				DropTarget && that
			) -> DropTarget & = delete;

			#pragma endregion

			#pragma region implement IDropTarget

			// ReSharper disable CppInconsistentNaming CppEnforceFunctionDeclarationStyle

			virtual IFACEMETHODIMP DragEnter(
				IDataObject * pDataObj,
				DWORD         grfKeyState,
				POINTL        pt,
				DWORD *       pdwEffect
			) override {
				return thiz.m_host->execute_platform_task<HRESULT>(
					std::function{[] {
						return S_FALSE;
					}},
					std::function{[&] {
						auto state_h = HRESULT{};
						auto window = thiz.m_host->get_current_window();
						auto point = POINT{
							.x = pt.x,
							.y = pt.y,
						};
						*pdwEffect = DROPEFFECT_NONE;
						thiz.m_helper->DragEnter(window, pDataObj, &point, *pdwEffect);
						auto drop_format = FORMATETC{
							.cfFormat = CF_HDROP,
							.ptd = nullptr,
							.dwAspect = DVASPECT_CONTENT,
							.lindex = -1,
							.tymed = TYMED_HGLOBAL,
						};
						state_h = pDataObj->QueryGetData(&drop_format);
						thiz.m_allow = state_h == S_OK;
						if (thiz.m_allow) {
							thiz.m_host->execute_platform_task_switch<void>(
								false,
								true,
								[&] {
									thiz.m_host->invoke_receive_application_drag_enter();
									return;
								}
							);
						}
						return S_OK;
					}}
				);
			}

			virtual IFACEMETHODIMP DragOver(
				DWORD   grfKeyState,
				POINTL  pt,
				DWORD * pdwEffect
			) override {
				return thiz.m_host->execute_platform_task<HRESULT>(
					std::function{[] {
						return S_FALSE;
					}},
					std::function{[&] {
						auto state_b = BOOL{};
						auto window = thiz.m_host->get_current_window();
						auto point = POINT{
							.x = pt.x,
							.y = pt.y,
						};
						*pdwEffect = !thiz.m_allow ? DROPEFFECT_NONE : DROPEFFECT_LINK;
						thiz.m_helper->DragOver(&point, *pdwEffect);
						if (thiz.m_allow) {
							state_b = ScreenToClient(window, &point);
							winrt::check_bool(state_b);
							auto display_density = thiz.m_host->query_display_density();
							auto location_x = static_cast<std::int64_t>(std::llround(point.x / display_density));
							auto location_y = static_cast<std::int64_t>(std::llround(point.y / display_density));
							thiz.m_host->execute_platform_task_switch<void>(
								false,
								true,
								[&, location_x = std::move(location_x), location_y = std::move(location_y)] {
									thiz.m_host->invoke_receive_application_drag_over(location_x, location_y);
									return;
								}
							);
						}
						return S_OK;
					}}
				);
			}

			virtual IFACEMETHODIMP DragLeave(
			) override {
				return thiz.m_host->execute_platform_task<HRESULT>(
					std::function{[] {
						return S_FALSE;
					}},
					std::function{[&] {
						thiz.m_helper->DragLeave();
						if (thiz.m_allow) {
							thiz.m_allow = false;
							thiz.m_host->execute_platform_task_switch<void>(
								false,
								true,
								[&] {
									thiz.m_host->invoke_receive_application_drag_leave();
									return;
								}
							);
						}
						return S_OK;
					}}
				);
			}

			virtual IFACEMETHODIMP Drop(
				IDataObject * pDataObj,
				DWORD         grfKeyState,
				POINTL        pt,
				DWORD *       pdwEffect
			) override {
				return thiz.m_host->execute_platform_task<HRESULT>(
					std::function{[] {
						return S_FALSE;
					}},
					std::function{[&] {
						auto state_h = HRESULT{};
						auto point = POINT{
							.x = pt.x,
							.y = pt.y,
						};
						*pdwEffect = DROPEFFECT_NONE;
						thiz.m_helper->Drop(pDataObj, &point, *pdwEffect);
						if (thiz.m_allow) {
							thiz.m_allow = false;
							auto drop_format = FORMATETC{
								.cfFormat = CF_HDROP,
								.ptd = nullptr,
								.dwAspect = DVASPECT_CONTENT,
								.lindex = -1,
								.tymed = TYMED_HGLOBAL,
							};
							auto drop_storage = STGMEDIUM{};
							state_h = pDataObj->GetData(&drop_format, &drop_storage);
							winrt::check_hresult(state_h);
							auto _1 = make_finalizer(
								[&] {
									ReleaseStgMedium(&drop_storage);
								}
							);
							auto drop_handle = static_cast<HDROP>(GlobalLock(drop_storage.hGlobal));
							winrt::check_pointer(drop_handle);
							auto _2 = make_finalizer(
								[&] {
									GlobalUnlock(drop_storage.hGlobal);
								}
							);
							auto drop_count = DragQueryFileW(drop_handle, 0xFFFFFFFF, nullptr, 0);
							auto target = std::vector<std::string>{};
							for (auto target_index = UINT{0}; target_index < drop_count; ++target_index) {
								auto target_item_path_length = DragQueryFileW(drop_handle, target_index, nullptr, 0);
								auto target_item_path_data = std::vector<WCHAR>{};
								target_item_path_data.resize(static_cast<std::size_t>(target_item_path_length + 1));
								target_item_path_length = DragQueryFileW(drop_handle, target_index, target_item_path_data.data(), static_cast<UINT>(target_item_path_data.size()));
								assert_test(target_item_path_length == static_cast<UINT>(target_item_path_data.size() - 1));
								auto target_item_path = winrt::to_string(std::wstring_view{target_item_path_data.data(), static_cast<std::size_t>(target_item_path_length)});
								auto target_item_path_long = thiz.m_host->query_storage_long_path(target_item_path);
								target.emplace_back(target_item_path_long);
							}
							thiz.m_host->execute_platform_task_switch<void>(
								false,
								true,
								[&, target = std::move(target)] {
									thiz.m_host->invoke_receive_application_drag_drop(target);
									return;
								}
							);
						}
						return S_OK;
					}}
				);
			}

			// ReSharper restore CppInconsistentNaming CppEnforceFunctionDeclarationStyle

			#pragma endregion

		};

		#pragma endregion

		#pragma region utility

		inline static constexpr auto k_window_message_identifier_for_foreground = UINT{WM_USER + 0x1000 + 1};

		inline static constexpr auto k_window_data_identifier_for_link = UINT{WM_USER + 0x2000 + 1};

		// ----------------

		template <typename TResult>
		auto execute_platform_task(
			std::optional<std::function<TResult ()>> && fallback_action,
			std::function<TResult ()> &&                task_action
		) -> TResult {
			auto task = [&] {
				try {
					return task_action();
				}
				catch (...) {
					if (!fallback_action.has_value()) {
						throw;
					}
					auto exception_message = thiz.parse_current_exception();
					thiz.execute_platform_task_switch<void>(
						false,
						false,
						[&, exception_message = std::move(exception_message)] {
							thiz.invoke_receive_platform_exception(exception_message);
							return;
						}
					);
					return fallback_action.value()();
				}
			};
			return task();
		}

		template <typename TResult>
		auto execute_platform_task_switch(
			bool const &                 on_main,
			bool const &                 allow_report,
			std::function<TResult ()> && task_action
		) -> std::future<TResult> {
			auto result = std::make_shared<std::promise<TResult>>();
			auto task = [&, allow_report, task_action = std::move(task_action), result] {
				try {
					if constexpr (std::is_same_v<TResult, void>) {
						task_action();
						result->set_value();
					}
					else {
						result->set_value(task_action());
					}
					return;
				}
				catch (...) {
					result->set_exception(std::current_exception());
					if (allow_report) {
						auto exception_message = thiz.parse_current_exception();
						thiz.execute_platform_task_switch<void>(
							false,
							false,
							[&, exception_message = std::move(exception_message)] {
								thiz.invoke_receive_platform_exception(exception_message);
								return;
							}
						);
					}
					return;
				}
			};
			try {
				if (on_main) {
					auto data = std::make_unique<std::function<void ()>>(std::move(task));
					auto posted = PostMessageW(thiz.m_window, k_window_message_identifier_for_foreground, 0, reinterpret_cast<LPARAM>(data.get()));
					assert_test(posted != FALSE);
					data.release();
				}
				else {
					std::thread{std::move(task)}.detach();
				}
			}
			catch (...) {
				result->set_exception(std::current_exception());
			}
			return result->get_future();
		}

		// ----------------

		template <typename TValue>
		auto encode_flutter_value(
			TValue && ripe
		) const -> flutter::EncodableValue {
			auto raw = flutter::EncodableValue{};
			if constexpr (std::is_same_v<TValue, bool>) {
				raw.emplace<bool>(std::move(ripe));
			}
			else if constexpr (std::is_same_v<TValue, std::int64_t>) {
				raw.emplace<std::int64_t>(std::move(ripe));
			}
			else if constexpr (std::is_same_v<TValue, std::optional<std::int64_t>>) {
				if (!ripe.has_value()) {
					raw.emplace<std::monostate>();
				}
				else {
					raw.emplace<std::int64_t>(std::move(ripe.value()));
				}
			}
			else if constexpr (std::is_same_v<TValue, std::string>) {
				raw.emplace<std::string>(std::move(ripe));
			}
			else if constexpr (std::is_same_v<TValue, std::vector<std::string>>) {
				raw.emplace<flutter::EncodableList>();
				for (auto & ripe_item : ripe) {
					std::get<flutter::EncodableList>(raw).emplace_back<std::string>(std::move(ripe_item));
				}
			}
			else if constexpr (std::is_same_v<TValue, std::vector<std::uint8_t>>) {
				raw.emplace<std::vector<std::uint8_t>>(std::move(ripe));
			}
			else {
				static_assert(false);
			}
			return raw;
		}

		template <typename TValue>
		auto decode_flutter_value(
			flutter::EncodableValue const & raw
		) const -> TValue {
			auto ripe = TValue{};
			if constexpr (std::is_same_v<TValue, bool>) {
				assert_test(std::holds_alternative<bool>(raw));
				if (std::holds_alternative<bool>(raw)) {
					ripe = std::get<bool>(raw);
				}
			}
			else if constexpr (std::is_same_v<TValue, std::int64_t>) {
				assert_test(std::holds_alternative<std::int32_t>(raw) || std::holds_alternative<std::int64_t>(raw));
				if (std::holds_alternative<std::int32_t>(raw)) {
					ripe = std::get<std::int32_t>(raw);
				}
				if (std::holds_alternative<std::int64_t>(raw)) {
					ripe = std::get<std::int64_t>(raw);
				}
			}
			else if constexpr (std::is_same_v<TValue, std::string>) {
				assert_test(std::holds_alternative<std::string>(raw));
				if (std::holds_alternative<std::string>(raw)) {
					ripe = std::get<std::string>(raw);
				}
			}
			else {
				static_assert(false);
			}
			return ripe;
		}

		auto extract_flutter_value_map(
			flutter::EncodableMap const & map,
			std::string_view const &      name
		) const -> flutter::EncodableValue const & {
			auto raw_name = flutter::EncodableValue{std::in_place_type_t<std::string>{}, name.data()};
			return map.at(raw_name);
		}

		auto infuse_flutter_value_map(
			flutter::EncodableMap &    map,
			std::string_view const &   name,
			flutter::EncodableValue && value
		) const -> void {
			auto raw_name = flutter::EncodableValue{std::in_place_type_t<std::string>{}, name.data()};
			map.emplace(std::move(raw_name), std::move(value));
			return;
		}

		// ----------------

		auto check_application_packaged(
		) const -> bool {
			auto length = UINT32{};
			auto state_l = GetCurrentPackageFullName(&length, nullptr);
			return state_l != APPMODEL_ERROR_NO_PACKAGE;
		}

		auto query_application_identifier(
		) const -> std::string {
			if (!thiz.check_application_packaged()) {
				return std::string{"com.twinstar.twinning.assistant"};
			}
			return winrt::to_string(winrt::Windows::ApplicationModel::Package::Current().Id().Name());
		}

		auto query_application_name(
		) const -> std::string {
			if (!thiz.check_application_packaged()) {
				return std::string{"Twinning Assistant"};
			}
			return winrt::to_string(winrt::Windows::ApplicationModel::Package::Current().DisplayName());
		}

		// ----------------

		auto parse_current_exception(
		) const -> std::string {
			auto message = std::string{};
			try {
				std::rethrow_exception(std::current_exception());
			}
			catch (std::exception & e) {
				message = e.what();
			}
			catch (winrt::hresult_error & e) {
				message = winrt::to_string(e.message());
			}
			catch (...) {
				message = "UnknownException";
			}
			return message;
		}

		auto open_external_link(
			std::string const & link
		) const -> void {
			auto state_hi = HINSTANCE{};
			auto link_h = winrt::to_hstring(link);
			state_hi = ShellExecuteW(nullptr, L"open", link_h.data(), nullptr, nullptr, SW_SHOWNORMAL);
			assert_test(reinterpret_cast<INT_PTR>(state_hi) > 32);
			return;
		}

		auto query_display_density(
		) const -> double {
			auto window = thiz.get_current_window();
			auto dpi = GetDpiForWindow(window);
			return dpi / 96.0;
		}

		auto get_current_monitor(
		) const -> HMONITOR {
			auto window = thiz.get_current_window();
			auto monitor = MonitorFromWindow(window, MONITOR_DEFAULTTONULL);
			winrt::check_pointer(monitor);
			return monitor;
		}

		auto get_current_window(
		) const -> HWND {
			auto window = thiz.m_window;
			assert_test(window != nullptr);
			return window;
		}

		auto query_known_folder_path(
			KNOWNFOLDERID const & type
		) const -> std::string {
			auto state_h = HRESULT{};
			auto path_p = LPWSTR{};
			state_h = SHGetKnownFolderPath(type, 0, nullptr, &path_p);
			winrt::check_hresult(state_h);
			auto path_h = std::wstring{path_p};
			CoTaskMemFree(path_p);
			return winrt::to_string(path_h);
		}

		auto query_storage_long_path(
			std::string const & source
		) const -> std::string {
			auto state_d = DWORD{};
			auto source_h = winrt::to_hstring(source);
			auto destination_h = std::wstring{};
			if (!source.empty()) {
				state_d = GetLongPathNameW(source_h.data(), destination_h.data(), 0);
				assert_test(state_d != 0);
				destination_h.resize(state_d);
				state_d = GetLongPathNameW(source_h.data(), destination_h.data(), static_cast<DWORD>(destination_h.size()));
				assert_test(state_d == destination_h.size() - 1);
				destination_h.resize(destination_h.size() - 1);
			}
			return winrt::to_string(destination_h);
		}

		auto resolve_shell_item_path(
			winrt::com_ptr<IShellItem> const & item
		) const -> std::string {
			auto state_h = HRESULT{};
			auto item_display = LPWSTR{};
			state_h = item->GetDisplayName(SIGDN_FILESYSPATH, &item_display);
			winrt::check_hresult(state_h);
			auto item_display_h = std::wstring{item_display};
			CoTaskMemFree(item_display);
			return winrt::to_string(item_display_h);
		}

		auto bring_window_to_foreground(
			HWND const & window
		) const -> void {
			if (IsIconic(window)) {
				ShowWindow(window, SW_RESTORE);
			}
			keybd_event(VK_MENU, 0, 0, 0);
			keybd_event(VK_MENU, 0, KEYEVENTF_KEYUP, 0);
			SetForegroundWindow(window);
			return;
		}

		#pragma endregion

	};

}

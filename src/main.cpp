#include <ql/ql.hpp>

namespace data
{
	ql::file_encrypter builder;
	bool use_encryption = true;
}

enum class cipher_mode
{
	ultra_fast,
	fast,
	mid,
	secure,
	very_secure,
	none
};

void confirm_file_count(ql::size split_size, ql::size total_size)
{
	auto file_count = (total_size - 1) / split_size + 1;

	if (file_count <= 100)
		return;

	while (true)
	{
		ql::print("are you sure you want to create > ", file_count, " files? (y/n) > ");
		auto input = ql::get_input();

		if (ql::string_equals_ignore_case(input, "y"))
			return;

		else if (ql::string_equals_ignore_case(input, "n"))
		{
			ql::println();
			ql::println(ql::to_string_repeat("-", 100));
			ql::println();
			return;
		}
	}
}

ql::size parse_size_unit(const std::string& type, double amount)
{
	constexpr auto by = 1.0;
	constexpr auto bi = 3.0;

	if (ql::string_equals_ignore_case(type, "b"))
		return ql::size_cast(amount);

	else if (ql::string_equals_ignore_case(type, "kb"))
		return ql::size_cast(amount * ql::pow(10.0, bi * 1.0));

	else if (ql::string_equals_ignore_case(type, "kib"))
		return ql::size_cast(amount * ql::pow(1024.0, by * 1.0));

	else if (ql::string_equals_ignore_case(type, "mb"))
		return ql::size_cast(amount * ql::pow(10.0, bi * 2.0));

	else if (ql::string_equals_ignore_case(type, "mib"))
		return ql::size_cast(amount * ql::pow(1024.0, by * 2.0));

	else if (ql::string_equals_ignore_case(type, "gb"))
		return ql::size_cast(amount * ql::pow(10.0, bi * 3.0));

	else if (ql::string_equals_ignore_case(type, "gib"))
		return ql::size_cast(amount * ql::pow(1024.0, by * 3.0));

	else if (ql::string_equals_ignore_case(type, "tb"))
		return ql::size_cast(amount * ql::pow(10.0, bi * 4.0));

	else if (ql::string_equals_ignore_case(type, "tib"))
		return ql::size_cast(amount * ql::pow(1024.0, by * 4.0));

	return 0;
}

ql::size get_input_size(ql::size total_size)
{
	while (true)
	{
		ql::print("enter split size [enter to ignore] (e.g. 50 mib) > ");
		auto input = ql::get_input();

		if (input.empty())
			return ql::size_max;

		auto split = ql::string_split(input, ' ');

		if (split.size() == 2u)
		{
			auto amount = ql::f64_cast(split[0u]);
			auto type = split[1u];
			auto result = parse_size_unit(type, amount);

			if (result == 0)
				continue;

			confirm_file_count(result, total_size);
			return result;
		}
		else if (split.size() == 1u)
		{
			auto result = ql::size_cast(split[0u]);
			confirm_file_count(result, total_size);
			return result;
		}
	}
}

bool get_encryption_mode()
{
	while (true)
	{
		ql::print("encrypt or decrypt? (e/d) > ");
		auto input = ql::get_input();

		if (ql::string_equals_ignore_case(input, "e"))
			return true;

		else if (ql::string_equals_ignore_case(input, "d"))
			return false;
	}
}

std::string get_encryption_key()
{
	ql::println();
	ql::println(ql::to_string_repeat("-", 100));
	ql::println();
	ql::print("input encryption key > ");

	return ql::get_hidden_input();
}

std::pair<cipher_mode, ql::aes::mode> get_cipher_mode()
{
	cipher_mode mode = cipher_mode::none;
	ql::aes::mode aes_mode = ql::aes::mode::_128;

	while (true)
	{
		ql::print("cipher mode (AES / QPL):\n128 / 192 / 256 --- ULTRA FAST / FAST / MID / SECURE / VERY SECURE > ");
		auto input = ql::get_input();

		if (input == "128")
			aes_mode = ql::aes::mode::_128;

		else if (input == "192")
			aes_mode = ql::aes::mode::_192;

		else if (input == "256")
			aes_mode = ql::aes::mode::_256;

		else if (ql::string_equals_ignore_case(input, "ULTRA FAST") || ql::string_equals_ignore_case(input, "u"))
			mode = cipher_mode::ultra_fast;

		else if (ql::string_equals_ignore_case(input, "FAST") || ql::string_equals_ignore_case(input, "f"))
			mode = cipher_mode::fast;

		else if (ql::string_equals_ignore_case(input, "MID") || ql::string_equals_ignore_case(input, "m"))
			mode = cipher_mode::mid;

		else if (ql::string_equals_ignore_case(input, "SECURE") || ql::string_equals_ignore_case(input, "s"))
			mode = cipher_mode::secure;

		else if (input.empty() || ql::string_equals_ignore_case(input, "VERY SECURE") || ql::string_equals_ignore_case(input, "v"))
			mode = cipher_mode::very_secure;

		else
			continue;

		break;
	}

	return { mode, aes_mode };
}

std::string get_output_name()
{
	ql::println();
	ql::println(ql::to_string_repeat("-", 100));
	ql::println();

	auto default_name = data::builder.common_branch.get_full_name();
	ql::print("output name? [enter to use \"", default_name, "\"] > ");

	auto input = ql::get_input();

	return input.empty() ? default_name : input;
}

ql::filesys::paths encrypt_files(const std::string& key, const std::string& name, cipher_mode mode, ql::aes::mode aes_mode, ql::size split_size)
{
	if (mode == cipher_mode::none)
		return data::builder.encrypt(key, name, aes_mode, "", split_size);

	switch (mode)
	{
	case cipher_mode::ultra_fast:
		return data::builder.encrypt(key, name, ql::encrypt_ultra_fast, "", split_size);

	case cipher_mode::fast:
		return data::builder.encrypt(key, name, ql::encrypt_fast, "", split_size);

	case cipher_mode::mid:
		return data::builder.encrypt(key, name, ql::encrypt_mid, "", split_size);

	case cipher_mode::secure:
		return data::builder.encrypt(key, name, ql::encrypt_secure, "", split_size);

	case cipher_mode::very_secure:
		return data::builder.encrypt(key, name, ql::encrypt_very_secure, "", split_size);

	default:
		return ql::filesys::paths{};
	}
}

ql::filesys::paths decrypt_files(const std::string& key, cipher_mode mode, ql::aes::mode aes_mode)
{
	if (mode == cipher_mode::none)
		return data::builder.decrypt(key, aes_mode);

	switch (mode)
	{
	case cipher_mode::ultra_fast:
		return data::builder.decrypt(key, ql::decrypt_ultra_fast);

	case cipher_mode::fast:
		return data::builder.decrypt(key, ql::decrypt_fast);

	case cipher_mode::mid:
		return data::builder.decrypt(key, ql::decrypt_mid);

	case cipher_mode::secure:
		return data::builder.decrypt(key, ql::decrypt_secure);

	case cipher_mode::very_secure:
		return data::builder.decrypt(key, ql::decrypt_very_secure);

	default:
		return ql::filesys::paths{};
	}
}

void prompt_file_deletion(const std::vector<std::string>& args)
{
	ql::filesys::paths p;
	for (auto& i : args)
		p.push_back(i);

	p.print_tree();

	while (true)
	{
		if (p.size() == 1u)
			ql::print("\n ^ DELETE this original", data::use_encryption ? " " : " encrypted ", "file? [enter to ignore] (y/n) > ");
		else
			ql::print("\n ^ DELETE these original", data::use_encryption ? " " : " encrypted ", "files? [enter to ignore] (y/n) > ");

		auto input = ql::get_input();

		if (input.empty())
			break;

		if (ql::string_equals_ignore_case(input, "y"))
		{
			for (auto& i : args)
				ql::filesys::remove(i);
			break;
		}
		else if (ql::string_equals_ignore_case(input, "n"))
			break;
	}
}

int main(int argc, char** argv) try
{
	std::vector<std::string> args(argc - 1);
	for (ql::i32 i = 0; i < argc - 1; ++i)
		args[i] = argv[i + 1];

	if (args.empty())
	{
		ql::println("drag a folder or file/s on this executable.");
		ql::system_pause();
		return 0;
	}

	// get encryption/decryption mode
	data::use_encryption = get_encryption_mode();

	// get encryption key
	auto key = get_encryption_key();

	// get cipher mode
	ql::println();
	ql::println(ql::to_string_repeat("-", 100));
	ql::println();
	auto [cipher_mode, aes_mode] = get_cipher_mode();

	// get split size for encryption
	ql::println();
	ql::println(ql::to_string_repeat("-", 100));
	ql::println();
	ql::size split_size = ql::size_max;
	if (data::use_encryption)
	{
		ql::size file_size = 0u;
		for (auto& arg : args)
			file_size += ql::filesys::path(arg).file_size_recursive();

		split_size = get_input_size(file_size);
	}

	// add files to builder
	for (auto& arg : args)
		data::builder.add(arg);

	// get output name for encryption
	std::string encryption_name;
	if (data::use_encryption)
		encryption_name = get_output_name();

	// perform encryption/decryption
	ql::println();
	ql::println(ql::to_string_repeat("-", 100));
	ql::println();

	ql::print(data::use_encryption ? "encrypting . . . " : "decrypting . . . ");

	ql::clock clock;
	ql::filesys::paths tree;

	if (data::use_encryption)
		tree = encrypt_files(key, encryption_name, cipher_mode, aes_mode, split_size);

	else
		tree = decrypt_files(key, cipher_mode, aes_mode);

	ql::println("done. took ", clock.elapsed_str());
	tree.print_tree();

	// prompt for file deletion
	ql::println();
	ql::println(ql::to_string_repeat("-", 100));
	ql::println();
	prompt_file_deletion(args);

	return 0;
}
catch (std::exception& any)
{
	if (!data::use_encryption)
	{
		ql::println();
		ql::println(ql::to_string_repeat("-", 100));
		ql::println();
		ql::println("decryption FAILED. key was wrong.");
		ql::println();
		ql::println(ql::to_string_repeat("-", 100));
		ql::println();
	}
	else
		ql::println("caught exception:\n", any.what());

	ql::system_pause();
	return 1;
}
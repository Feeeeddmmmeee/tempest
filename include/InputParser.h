#pragma once

#include <functional>
#include <sstream>
#include <stdexcept>
#include <vector>
#include <iomanip>

class InputParser
{
	public:
		InputParser(std::string desc, std::string help = "") :
			programDescription(desc), 
			helpFooter(help)
			{}

		std::string getProgramName() const
		{
			return programName;
		}

		void parse(int argc, char *argv[])
		{
			programName = argc == 0 ? "program" : argv[0];

			// Reset argument presence (in case we're parsing again idk)
			for(auto &arg : args) arg.present = 0;

			for(int i = 1; i < argc; ++i)
			{
				std::string_view token = argv[i];
				if(token == "--")
				{
					if(i+1 < argc)
						throw std::runtime_error("unexpected positional argument: " + std::string(argv[i+1]));

					break;
				}

				auto sep = token.find('=');
				auto name = token.substr(0, sep);

				auto argP = findArg(name);

				if(!argP)
					throw std::runtime_error("unknown option: " + std::string(name));
				if(argP->isFlag)
				{
					if(sep != std::string_view::npos)
						throw std::runtime_error("unexpected value for " + std::string(name));
					else
					{
						argP->present = 1;
						continue;
					}
				}

				// Argument is found and not a flag
				std::string_view value;
				if(sep != std::string_view::npos) value = token.substr(sep+1);
				else
				{
					if(i + 1 >= argc || std::string_view(argv[i+1]) == "--")
						throw std::runtime_error("missing value for " + std::string(name));
					value = argv[++i];
				}

				if(argP->assign(value))
					throw std::runtime_error("failed to parse value given to " + std::string(name) + ": " + std::string(value));

				argP->present = 1;
			}
		}

		void addFlag(char shortName, std::string longName, std::string description, int helpGroup=0)
		{
			registerArgument({
					shortName,
					longName,
					description,
					helpGroup,
					{},
					true
					});
		}

		template<typename T>
		void addOption(T &out, char shortName, std::string longName,
				std::string description, int helpGroup=0)
		{
			registerArgument({
					shortName,
					longName,
					description,
					helpGroup,
					[&out](std::string_view value)
					{
						if constexpr (std::is_same<T, std::string>())
						{
							out = value;
							return 0;
						}
						else
						{
							std::istringstream stream{std::string(value)};
							T parsed;

							// Failed to parse
							if(!(stream>>parsed)) return 1;

							// Found leftover characters i.e. failed to parse
							stream>>std::ws;
							if(!stream.eof()) return 1;

							out = parsed;
							return 0;
						}
					}
					});
		}

		bool has(std::string name)
		{
			for(const auto &arg : args)
			{
				if(arg.longName == name)
					return arg.present;
			}
			return 0;
		}

		std::string help()
		{
			std::ostringstream helpMsg;
			if(programDescription.length())
				helpMsg << programDescription << "\n\n";

			helpMsg << "Usage:\n  " << programName << " [options]...\n";
			if(args.size()) helpMsg << '\n';

			size_t maxLabel = 0;
			for(const auto &arg : args)
				maxLabel = std::max(maxLabel, arg.getLabel().size());

			helpMsg<<"Options:\n";
			int group = 0;
			for(const auto &arg : args)
			{
				if(arg.helpGroup != group)
				{
					helpMsg << '\n';
					group = arg.helpGroup;
				}

				helpMsg<<"  "<<std::left<<std::setw(maxLabel + 4)
					<<arg.getLabel()<<arg.description<<'\n';

			}
			
			if(helpFooter.length()) helpMsg << '\n' + helpFooter + '\n';

			return helpMsg.str();
		}

	private:
		struct Argument
		{
			char shortName;
			std::string longName;
			std::string description;
			int helpGroup;

			std::function<bool(std::string_view)> assign;

			bool isFlag = 0;
			bool present = 0;

			std::string getLabel() const
			{
				std::string label;
				if(shortName)
				{
					label += '-';
					label += shortName;
					label += ", ";
				}

				label += "--" + longName;
				if(!isFlag) label += " <value>";

				return label;
			}
		};

		std::string programName;
		std::string programDescription;
		std::string helpFooter;

		std::vector<Argument> args;

		Argument *findArg(std::string_view name)
		{
			if(name.starts_with("--"))
			{
				name = name.substr(2);
				for(auto &arg : args)
				{
					if(name == arg.longName) return &arg;
				}
			}

			if(name.size() == 2 && name[0] == '-')
			{
				for(auto &arg : args)
				{
					if(name[1] == arg.shortName) return &arg;
				}
			}

			return nullptr;
		}

		void registerArgument(Argument arg)
		{
			for(const auto &other : args)
			{
				if(arg.longName == other.longName || 
						(arg.shortName == other.shortName && arg.shortName != 0))
					throw std::runtime_error("duplicate argument: " + arg.longName);
			}

			args.push_back(arg);
		}
};

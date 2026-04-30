
#include <ai_navagation.h>

bool PEngine::AI::NavigationSpatialParser::m_s_ClearContainerBeforeAddingToIt = true;
bool PEngine::AI::NavigationSpatialParser::m_s_forceNeighbourChecks = false;


bool PEngine::AI::NavigationSpatialParser::LoadFile(const std::string& file)
{
	DataBlock dataBlock = Filesystem::Load(file);
	std::string jsonFileData = "";

	for (size_t i = 0; i < dataBlock.size(); i++)
	{
		jsonFileData = jsonFileData + ((char)dataBlock[i]);
	}

	return LoadString(jsonFileData);
}

bool PEngine::AI::NavigationSpatialParser::LoadString(const std::string& string)
{
	nlohmann::json parseObject = nlohmann::json();

	if (ParseString(string, &parseObject) == false)
	{
		return false;
	}

	if (m_s_ClearContainerBeforeAddingToIt == true)
	{
		NavigationSpatialContainer::RemoveAllNodes();
	}

	if (ParseJson(parseObject) == false)
	{
		NavigationSpatialContainer::RemoveAllNodes();
		return false;
	}

	return true;
}


bool PEngine::AI::NavigationSpatialParser::ParseString(const std::string& text, nlohmann::json* out)
{
	(*out) = nlohmann::json::parse(text, nullptr, false);

	return out->is_discarded();
}

bool PEngine::AI::NavigationSpatialParser::ParseJson(const nlohmann::json& rootObject)
{
	std::string objectTypeVol = "Volume";
	std::string objectTypeFix = "Fixture";

	if (rootObject.is_array() == false)
	{
		return false;
	}

	for (size_t i = 0; i < rootObject.size(); i++)
	{
		//simple collection of object validation checks
		if (ValidateObject(rootObject.at(i)) == false)
		{
			return false;
		}

		NavigationSpatialNode newNode = NavigationSpatialNode();

		//volume shape
		if (((std::string)rootObject.at(i)["Type"]) == objectTypeVol)
		{
			//shape check
			if
			(
				rootObject.at(i)["Shape"].size() < 6 ||
				rootObject.at(i)["Shape"].at(0).is_number_float() == false ||
				rootObject.at(i)["Shape"].at(1).is_number_float() == false ||
				rootObject.at(i)["Shape"].at(2).is_number_float() == false ||

				rootObject.at(i)["Shape"].at(3).is_number_float() == false ||
				rootObject.at(i)["Shape"].at(4).is_number_float() == false ||
				rootObject.at(i)["Shape"].at(5).is_number_float() == false
			)
			{
				return false;
			}

			//adds a box with this vector
			float x = (float)rootObject.at(i)["Shape"].at(0);
			float y = (float)rootObject.at(i)["Shape"].at(1);
			float z = (float)rootObject.at(i)["Shape"].at(2);

			float xo = (float)rootObject.at(i)["Shape"].at(0);
			float yo = (float)rootObject.at(i)["Shape"].at(1);
			float zo = (float)rootObject.at(i)["Shape"].at(2);

			newNode.m_fixures.push_back(glm::vec3(x +xo, y +yo, z +zo));
			newNode.m_fixures.push_back(glm::vec3(x -xo, y +yo, z +zo));
			newNode.m_fixures.push_back(glm::vec3(x +xo, y -yo, z +zo));
			newNode.m_fixures.push_back(glm::vec3(x -xo, y -yo, z +zo));

			newNode.m_fixures.push_back(glm::vec3(x -xo, y -yo, z -zo));
			newNode.m_fixures.push_back(glm::vec3(x +xo, y -yo, z -zo));
			newNode.m_fixures.push_back(glm::vec3(x -xo, y +yo, z -zo));
			newNode.m_fixures.push_back(glm::vec3(x -xo, y +yo, z -zo));
		}

		//fixure shape
		if (((std::string)rootObject.at(i)["Type"]) == objectTypeFix)
		{
			//loops thougth fixture points
			for (size_t o = 0; o < rootObject.at(i)["Shape"].size(); o++)
			{				
				if
				(
					rootObject.at(i)["Shape"].at(o).is_array() == false ||
					rootObject.at(i)["Shape"].at(o).size() < 3 ||
					rootObject.at(i)["Shape"].at(0).is_number_float() == false ||
					rootObject.at(i)["Shape"].at(o).at(1).is_number_float() == false ||
					rootObject.at(i)["Shape"].at(o).at(2).is_number_float() == false
				)
				{
					return false;
				}

				//adds points
				float x = (float)rootObject.at(i)["Shape"].at(o).at(0);
				float y = (float)rootObject.at(i)["Shape"].at(o).at(1);
				float z = (float)rootObject.at(i)["Shape"].at(o).at(2);

				newNode.m_fixures.push_back(glm::vec3(x, y, z));
			}
		}

		//adding connections and nebigors
		if (rootObject.at(i).count("Connections") >= 1)
		{
			//adding connections
			for (size_t o = 0; o < rootObject.at(i)["Connections"].size(); o++)
			{
				if (rootObject.at(i)["Connections"].at(o).is_number_integer() == false)
				{
					return false;
				}

				newNode.m_spatialContainerNeighbours.push_back((unsigned int)rootObject.at(i)["Connections"].at(o));
			}

			//node adding
			if (m_s_forceNeighbourChecks == false)
			{
				NavigationSpatialContainer::AddNodeWithoutNeighbourChecks(newNode);
			}
			else
			{
				NavigationSpatialContainer::AddNode(newNode);
			}
		}
		else
		{
			NavigationSpatialContainer::AddNode(newNode);
		}
	}


	return true;
}

bool PEngine::AI::NavigationSpatialParser::ValidateObject(const nlohmann::json& subObject)
{
	std::string objectTypeVol = "Volume";
	std::string objectTypeFix = "Fixture";

	if (subObject.is_object() == false)
	{
		return false;
	}

	if (subObject.count("Type") == 0)
	{
		return false;
	}

	if (subObject.count("Connections") != 0)
	{
		if (subObject["Connections"].is_array() == false)
		{
			return false;
		}
	}

	if (subObject["Type"].is_string() == false)
	{
		return false;
	}

	if (subObject["Shape"].is_array() == false)
	{
		return false;
	}

	if (subObject["Type"] != objectTypeVol && subObject["Type"] != objectTypeFix)
	{
		return false;
	}

	return true;
}
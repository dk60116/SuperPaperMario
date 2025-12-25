#pragma once
//#include "Client_Defines.h"
//#include "Engine_Defines.h"

BEGIN(Engine)
class CGameInstance;
END

BEGIN(Client)

class CTile_Loader
{
private:
	CTile_Loader();
public:
	~CTile_Loader();

public:
	void Save_Tile(string filePath);
	void Load_Tile(string filePath, LEVEL level);
private:
	CGameInstance* m_pGameInstance = { nullptr };
public:
	HRESULT Initialize();
	static unique_ptr<CTile_Loader> Create();
};

END
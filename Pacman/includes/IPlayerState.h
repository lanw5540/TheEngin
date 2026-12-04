class Player;

class IPlayerState
{
public:
	virtual ~IPlayerState() = default;
	virtual void OnEnter(Player* player) = 0;
	virtual void Execute(Player* player) = 0;
	virtual void OnExit(Player* player) = 0;
};

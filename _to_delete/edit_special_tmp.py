import re, sys, os
BOM=b"\xef\xbb\xbf"
root=sys.argv[1]; os.chdir(root)
def load(p): return open(p,"rb").read().decode("utf-8-sig").replace("\r\n","\n")
def save(p,s): open(p,"wb").write(BOM+s.replace("\n","\r\n").encode("utf-8"))
def rep(s,o,n,p):
    assert s.count(o)==1,(p,o[:70],s.count(o)); return s.replace(o,n)
def rep_re(s,pat,n,p):
    m=list(re.finditer(pat,s)); assert len(m)==1,(p,pat,len(m)); return s[:m[0].start()]+n+s[m[0].end():]

# ---- Boss.h / Boss.cpp : ClearBullets
p="Game/Boss/Boss.h"; s=load(p)
s=rep(s,"	void SpawnClones();   // 偽物を出す（第2形態からだけ。BTSpawnClones が呼ぶ）\n",
"	void SpawnClones();   // 偽物を出す（第2形態からだけ。BTSpawnClones が呼ぶ）\n	void ClearBullets();  // 弾（偽物の弾も）を全部消す（プレイヤーの必殺技の演出中）\n",p); save(p,s)
p="Game/Boss/Boss.cpp"; s=load(p)
s=s.rstrip("\n")+'''



/**
 * @brief 弾（偽物の弾も）を全部消す（プレイヤーの必殺技の演出中に GameScene が呼ぶ）
 *
 * @param なし
 *
 * @return なし
 */
void Boss::ClearBullets() {
	m_bullets.Clear();
	m_fakeBullets.Clear();
}
'''; save(p,s)

# ---- GameScene.h
p="Game/Game/GameScene.h"; s=load(p)
s=rep(s,'#include"Game/System/Hitstop.h"\n','#include"Game/System/Hitstop.h"\n#include"Game/System/SlowMotion.h"\n',p)
s=rep(s,"	Hitstop m_hitstop;\n","""	Hitstop m_hitstop;
	SlowMotion m_slowMotion;   ///< 必殺技がボスに当たったときのスロー
	static constexpr float SLOW_TIME  = 0.6f;   ///< スローの時間[秒]
	static constexpr float SLOW_SCALE = 0.3f;   ///< スロー中の時間の速さ

	bool FindSpecialTarget(Vector2D from, Vector2D& target);   // 必殺技のお札が追いかける、一番近い敵を探す
""",p); save(p,s)

# ---- GameScene.cpp
p="Game/Game/GameScene.cpp"; s=load(p)
s=rep_re(s,r"\t\tgameTime = 0\.0f;\n\t\}\n","""		gameTime = 0.0f;
	}

	// 必殺技がボスに当たったあとのスロー（本当の時間で減らす）
	m_slowMotion.Update(elapsedTime);
	gameTime *= m_slowMotion.GetScale();

	// 必殺技のカットイン中は、必殺技の演出だけ進めて、ほかは全部止める
	if (m_specialsttack.IsFreezing()) {
		m_specialsttack.UpdateFreeze(elapsedTime);
		return;
	}
""",p)
s=rep_re(s,r"\tm_specialsttack\.Update\(m_key, m_oldKey, gameTime, m_player\.GetPosition\(\), m_player\.GetFacing\(\)\);\n(\s*\n)*\tm_specialsttack\.CheckHit\(m_enemy, m_boss\);\n","""	// ===== 必殺技 =====
	Rect playerRect = m_player.GetRect();
	Vector2D playerCenter{ playerRect.x + playerRect.width / 2.0f, playerRect.y + playerRect.height / 2.0f };
	Vector2D specialTarget{};
	bool hasSpecialTarget = FindSpecialTarget(playerCenter, specialTarget);   // 一番近い敵（ボスは本物だけ）
	m_specialsttack.Update(m_key, m_oldKey, gameTime, playerCenter, m_player.GetFacing(), specialTarget, hasSpecialTarget);
	if (m_specialsttack.CheckHitEnemy(m_enemy)) {
		m_hitstop.Start(0.05f);
	}
	if (m_specialsttack.CheckHitBoss(m_boss)) {
		m_slowMotion.Start(SLOW_TIME, SLOW_SCALE);   // ボスに当たったらスロー
	}
	// 演出中は、ボスの弾を全部消す
	if (m_specialsttack.IsProtecting()) {
		m_boss.ClearBullets();
	}
""",p)
s=rep(s,"		m_specialsttack.CheckHit(minion, m_boss);\n","		if (m_specialsttack.CheckHitEnemy(minion)) {\n			m_hitstop.Start(0.05f);\n		}\n",p)
s=rep(s,"		if (isTouched) {\n","		if (isTouched && !m_specialsttack.IsProtecting()) {   // 必殺技の演出中は無敵\n",p)
s=rep(s,"	if (m_boss.HitBullet(m_player.GetRect())) {\n		m_player.TakeDamage(1);\n","	if (m_boss.HitBullet(m_player.GetRect()) && !m_specialsttack.IsProtecting()) {   // 必殺技の演出中は無敵\n		m_player.TakeDamage(1);\n",p)
s=rep(s,"	m_specialsttack.Render();\n","",p)
s=rep(s,"	m_boss.Render();\n","	m_boss.Render();\n	m_specialsttack.Render();   // 必殺技はボスより手前に描く（カットインが一番上）\n",p)
s=s.rstrip("\n")+'''



/**
 * @brief 必殺技のお札が追いかける、一番近い敵を探す（幽霊・雑魚・ボス。ボスは本物だけ）
 *
 * @param[in]  from   ここから一番近い敵を探す（プレイヤーの中心）
 * @param[out] target 見つかった敵の中心
 *
 * @return true：見つかった / false：敵がいない
 */
bool GameScene::FindSpecialTarget(Vector2D from, Vector2D& target) {
	bool  isFound = false;
	float nearest = 0.0f;   // 今まで見つけた中で一番近い距離（の2乗）

	// 四角の中心までの距離を調べて、一番近ければ覚える
	auto check = [&](Rect rect) {
		Vector2D center{ rect.x + rect.width / 2.0f, rect.y + rect.height / 2.0f };
		float dx = center.x - from.x;
		float dy = center.y - from.y;
		float distance = dx * dx + dy * dy;   // 比べるだけなので、ルートはいらない
		if (!isFound || distance < nearest) {
			isFound = true;
			nearest = distance;
			target = center;
		}
	};

	// 幽霊
	if (m_enemy.IsAlive()) {
		check(m_enemy.GetRect());
	}
	// 召喚された雑魚
	for (int i = 0; i < Minions::MAX_MINIONS; i++) {
		Enemy& minion = m_boss.GetMinion(i);
		if (minion.IsAlive()) {
			check(minion.GetRect());
		}
	}
	// ボス（本物だけ。形態の切りかわり中は狙わない）
	if (m_boss.IsAlive() && !m_boss.IsChangingPhase()) {
		check(m_boss.GetRect());
	}

	return isFound;
}
'''; save(p,s)

# ---- vcxproj / filters (SlowMotion)
p="rew.vcxproj"; s=load(p)
s=rep(s,'    <ClCompile Include="Game\\System\\Hitstop.cpp" />\n','    <ClCompile Include="Game\\System\\Hitstop.cpp" />\n    <ClCompile Include="Game\\System\\SlowMotion.cpp" />\n',p)
s=rep(s,'    <ClInclude Include="Game\\System\\Hitstop.h" />\n','    <ClInclude Include="Game\\System\\Hitstop.h" />\n    <ClInclude Include="Game\\System\\SlowMotion.h" />\n',p)
save(p,s)
p="rew.vcxproj.filters"; s=load(p)
m=re.search(r'    <ClCompile Include="Game\\System\\Hitstop.cpp">\n      <Filter>([^<]*)</Filter>\n    </ClCompile>\n',s); assert m
s=s.replace(m.group(0),m.group(0)+m.group(0).replace("Hitstop","SlowMotion"))
m=re.search(r'    <ClInclude Include="Game\\System\\Hitstop.h">\n      <Filter>([^<]*)</Filter>\n    </ClInclude>\n',s); assert m
s=s.replace(m.group(0),m.group(0)+m.group(0).replace("Hitstop","SlowMotion"))
save(p,s)
print("edit ok")

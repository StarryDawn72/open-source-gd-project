
<p align="center">
  <img src="banner.png" alt="Logo">
</p>

<h1 align="center">Manually verified reconstructions of Geometry Dash functions for modders</h1>

Welcome to the Open Source Geometry Dash Project. This is (hopefully) what I plan to be the most reliable source of information for reverse-engineered function implementations. Basically, I like wasting hours of my spare time and making myself suffer just so I can help the GD modding community.

## Verified for accuracy

Complex functions are verified by overriding the original and testing the behavior in-game.

*Note: if you see member variables that don't exist in the Geode bindings, that's because some of were renamed. A list of them can be found in [the markdown file](./RENAMED_BINDINGS.md)*.

## Versions in this repo
- 2.2091
- 2.2081

## Contribution (please read)

If you are in need of a function's code that isn't already on this list, or want to simply request an addition, please open a PR or message me on discord at @starrydawn72. All pull requests will go through manual confirmation before being added to the repository.
<br>
<br>
**Rules for submitting a function** through a pull request:
- Decompilation must be done in IDA, reconstructions using Ghidra will not be accepted
- Its behavior must be tested in-game by overriding the original using a Geode mod
- Member variables featured in [RENAMED_BINDINGS.md](./RENAMED_BINDINGS.md) must use their new name
- The function's opening brace should be on the next line (for consistency)
- Always prefer C-style casts over static_cast to match RobTop's coding style (e.g. `(RingObject*)m_touchingRings->objectAtIndex(i)`)

You should view the existing reconstructions on this repo to get an idea of the style before submission.

## Functions

### 2.2091

<details>
	<summary> <b>AchievementManager</b>  (1)</summary>
	<ul>
		<li><a href="./versions/2.2091/AchievementManager.cpp#L5">addManualAchievements</a></li>
	</ul>
</details>
<details>
	<summary> <b>CCCircleWave ✔️</b>  (11)</summary>
	<ul>
		<li><a href="./versions/2.2091/CCCircleWave.cpp#L5">updatePosition</a></li>
		<li><a href="./versions/2.2091/CCCircleWave.cpp#L10">~CCCircleWave</a></li>
		<li><a href="./versions/2.2091/CCCircleWave.cpp#L15">setPosition</a></li>
		<li><a href="./versions/2.2091/CCCircleWave.cpp#L26">draw</a></li>
		<li><a href="./versions/2.2091/CCCircleWave.cpp#L54">removeMeAndCleanup</a></li>
		<li><a href="./versions/2.2091/CCCircleWave.cpp#L62">baseSetup</a></li>
		<li><a href="./versions/2.2091/CCCircleWave.cpp#L76">init</a></li>
		<li><a href="./versions/2.2091/CCCircleWave.cpp#L118">create</a></li>
		<li><a href="./versions/2.2091/CCCircleWave.cpp#L131">create</a></li>
		<li><a href="./versions/2.2091/CCCircleWave.cpp#L136">followObject</a></li>
		<li><a href="./versions/2.2091/CCCircleWave.cpp#L150">updateTweenAction</a></li>
	</ul>
</details>
<details>
	<summary> <b>CCLightFlash ✔️</b>  (5)</summary>
	<ul>
		<li><a href="./versions/2.2091/CCLightFlash.cpp#L6">cleanupFlash</a></li>
		<li><a href="./versions/2.2091/CCLightFlash.cpp#L12">removeLights</a></li>
		<li><a href="./versions/2.2091/CCLightFlash.cpp#L19">~CCLightFlash</a></li>
		<li><a href="./versions/2.2091/CCLightFlash.cpp#L24">fadeAndRemove</a></li>
		<li><a href="./versions/2.2091/CCLightFlash.cpp#L56">showFlash</a></li>
	</ul>
</details>
<details>
	<summary> <b>CCLightning ✔️</b>  (26)</summary>
	<ul>
		<li><a href="./versions/2.2091/CCLightning.cpp#L7">~CCLightning</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L12">getOpacity</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L17">getDisplayedOpacity</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L22">setOpacity</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L27">getColor</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L32">setColor</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L37">isOpacityModifyRGB</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L42">setOpacityModifyRGB</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L47">updateDisplayedOpacity</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L52">isCascadeOpacityEnabled</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L57">setCascadeOpacityEnabled</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L62">getDisplayedColor</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L67">updateDisplayedColor</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L72">isCascadeColorEnabled</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L77">setCascadeColorEnabled</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L82">strikeFinished</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L87">getNextRandom</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L93">drawLightning</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L114">draw</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L131">strike</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L141">initWithStrikePoint</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L164">initWithStrikePoint</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L169">lightningWithStrikePoint</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L183">lightningWithStrikePoint</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L197">strikeRandom</a></li>
		<li><a href="./versions/2.2091/CCLightning.cpp#L203">strikeWithSeed</a></li>
	</ul>
</details>
<details>
	<summary> <b>CCLightStrip ✔️</b>  (4)</summary>
	<ul>
		<li><a href="./versions/2.2091/CCLightStrip.cpp#L5">draw</a></li>
		<li><a href="./versions/2.2091/CCLightStrip.cpp#L33">init</a></li>
		<li><a href="./versions/2.2091/CCLightStrip.cpp#L60">create</a></li>
		<li><a href="./versions/2.2091/CCLightStrip.cpp#L75">updateTweenAction</a></li>
	</ul>
</details>
<details>
	<summary> <b>CurrencyRewardLayer</b>  (11)</summary>
	<ul>
		<li><a href="./versions/2.2091/CurrencyRewardLayer.cpp#L9">~CurrencyRewardLayer</a></li>
		<li><a href="./versions/2.2091/CurrencyRewardLayer.cpp#L14">pulseSprite</a></li>
		<li><a href="./versions/2.2091/CurrencyRewardLayer.cpp#L29">incrementCount</a></li>
		<li><a href="./versions/2.2091/CurrencyRewardLayer.cpp#L41">incrementStarsCount</a></li>
		<li><a href="./versions/2.2091/CurrencyRewardLayer.cpp#L53">incrementMoonsCount</a></li>
		<li><a href="./versions/2.2091/CurrencyRewardLayer.cpp#L65">incrementDiamondsCount</a></li>
		<li><a href="./versions/2.2091/CurrencyRewardLayer.cpp#L77">incrementSpecialCount1</a></li>
		<li><a href="./versions/2.2091/CurrencyRewardLayer.cpp#L89">incrementSpecialCount2</a></li>
		<li><a href="./versions/2.2091/CurrencyRewardLayer.cpp#L101">createUnlockObject</a></li>
		<li><a href="./versions/2.2091/CurrencyRewardLayer.cpp#L106">createObjects</a></li>
		<li><a href="./versions/2.2091/CurrencyRewardLayer.cpp#L111">create</a></li>
	</ul>
</details>
<details>
	<summary> <b>EndLevelLayer</b>  (1)</summary>
	<ul>
		<li><a href="./versions/2.2091/EndLevelLayer.cpp#L7">getEndText</a></li>
	</ul>
</details>
<details>
	<summary> <b>GameObject</b>  (9)</summary>
	<ul>
		<li><a href="./versions/2.2091/GameObject.cpp#L5">getObjectRectDirty</a></li>
		<li><a href="./versions/2.2091/GameObject.cpp#L10">getObjectRect</a></li>
		<li><a href="./versions/2.2091/GameObject.cpp#L15">getObjectRectPointer</a></li>
		<li><a href="./versions/2.2091/GameObject.cpp#L27">slopeYPos</a></li>
		<li><a href="./versions/2.2091/GameObject.cpp#L69">slopeYPos</a></li>
		<li><a href="./versions/2.2091/GameObject.cpp#L79">slopeYPos</a></li>
		<li><a href="./versions/2.2091/GameObject.cpp#L84">getObjectRect</a></li>
		<li><a href="./versions/2.2091/GameObject.cpp#L114">getObjectRect2</a></li>
		<li><a href="./versions/2.2091/GameObject.cpp#L132">createAndAddParticle</a></li>
	</ul>
</details>
<details>
	<summary> <b>GJBaseGameLayer</b>  (73)</summary>
	<ul>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L17">playerTookDamage</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L19">addToSpeedObjects</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L21">updateDisabledObjectsLastPos</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L23">didRotateGameplay</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L25">checkForEnd</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L27">testTime</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L29">updateVerifyDamage</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L31">updateAttemptTime</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L33">activateEndTrigger</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L35">activatePlatformerEndTrigger</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L37">toggleGlitter</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L39">destroyPlayer</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L41">playGravityEffect</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L43">updateTimeLabel</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L45">checkSnapshot</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L47">toggleProgressbar</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L49">toggleInfoLabel</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L51">removeAllCheckpoints</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L53">toggleMusicInPractice</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L55">processCheckpoints</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L57">resetLevel</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L59">postUpdate</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L61">updateVisibility</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L63">manualUpdateObjectColors</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L65">checkSpawnAbuse</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L70">toggleGroundVisibility</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L72">toggleMGVisibility</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L74">toggleHideAttempts</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L76">flipArt</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L78">objectsCollided</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L83">removeBackground</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L91">removeMiddleground</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L99">asyncBGLoaded</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L105">asyncGLoaded</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L111">asyncMGLoaded</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L120">updateDebugDraw</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L369">playerCircleCollision</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L380">animateInGroundNew</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L382">stopAllGroundActions</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L388">getOtherPlayer</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L393">activateObjectControlTrigger</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L395">canTouchObject</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L413">getBumpMod</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L445">checkCollision</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L449">controlDynamicMoveCommand</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L454">triggerGravityChange</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L472">isGroupParentOf</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L479">getStickyGroup</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L484">getTargetGroup</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L490">getTargetGroupOrigin</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L496">reorderObjectSection</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L502">performMathRounding</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L516">togglePlayerVisibility</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L531">togglePlayerVisibility</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L537">restoreDefaultGameplayOffsetX</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L542">restoreDefaultGameplayOffsetY</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L547">preResumeGame</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L552">resetAudio</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L558">getPlayTimerMilli</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L563">getPlayTimerFullSeconds</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L568">addPoints</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L574">isPlayer2Button</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L579">processReplayCheckpoint</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L581">shakeCamera</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L593">stopCameraShake</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L598">limitCamera</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L611">applyShake</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L639">getActiveOrderSpawnObjects</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L653">activateCustomRing</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L676">addToObjectsToShow</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L688">gravBumpPlayer</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L713">activatedAudioTrigger</a></li>
		<li><a href="./versions/2.2091/GJBaseGameLayer.cpp#L721">preUpdateVisibility</a></li>
	</ul>
</details>
<details>
	<summary> <b>GJFlyGroundLayer ✔️</b>  (1)</summary>
	<ul>
		<li><a href="./versions/2.2091/GJFlyGroundLayer.cpp#L5">init</a></li>
	</ul>
</details>
<details>
	<summary> <b>GJGroundLayer ✔️</b>  (23)</summary>
	<ul>
		<li><a href="./versions/2.2091/GJGroundLayer.cpp#L10">showGround</a></li>
		<li><a href="./versions/2.2091/GJGroundLayer.cpp#L15">fadeOutGround</a></li>
		<li><a href="./versions/2.2091/GJGroundLayer.cpp#L20">fadeInFinished</a></li>
		<li><a href="./versions/2.2091/GJGroundLayer.cpp#L25">draw</a></li>
		<li><a href="./versions/2.2091/GJGroundLayer.cpp#L27">fadeInGround</a></li>
		<li><a href="./versions/2.2091/GJGroundLayer.cpp#L41">toggleVisible01</a></li>
		<li><a href="./versions/2.2091/GJGroundLayer.cpp#L53">toggleVisible02</a></li>
		<li><a href="./versions/2.2091/GJGroundLayer.cpp#L66">loadGroundSprites</a></li>
		<li><a href="./versions/2.2091/GJGroundLayer.cpp#L102">updateGroundPos</a></li>
		<li><a href="./versions/2.2091/GJGroundLayer.cpp#L108">updateGround01Color</a></li>
		<li><a href="./versions/2.2091/GJGroundLayer.cpp#L120">updateGround02Color</a></li>
		<li><a href="./versions/2.2091/GJGroundLayer.cpp#L134">createLine</a></li>
		<li><a href="./versions/2.2091/GJGroundLayer.cpp#L172">init</a></li>
		<li><a href="./versions/2.2091/GJGroundLayer.cpp#L259">create</a></li>
		<li><a href="./versions/2.2091/GJGroundLayer.cpp#L272">updateGroundWidth</a></li>
		<li><a href="./versions/2.2091/GJGroundLayer.cpp#L305">updateLineBlend</a></li>
		<li><a href="./versions/2.2091/GJGroundLayer.cpp#L318">hideShadows</a></li>
		<li><a href="./versions/2.2091/GJGroundLayer.cpp#L327">updateShadows</a></li>
		<li><a href="./versions/2.2091/GJGroundLayer.cpp#L336">scaleGround</a></li>
		<li><a href="./versions/2.2091/GJGroundLayer.cpp#L350">updateShadowXPos</a></li>
		<li><a href="./versions/2.2091/GJGroundLayer.cpp#L365">deactivateGround</a></li>
		<li><a href="./versions/2.2091/GJGroundLayer.cpp#L371">positionGround</a></li>
		<li><a href="./versions/2.2091/GJGroundLayer.cpp#L376">getGroundY</a></li>
	</ul>
</details>
<details>
	<summary> <b>GravityEffectSprite ✔️</b>  (3)</summary>
	<ul>
		<li><a href="./versions/2.2091/GravityEffectSprite.cpp#L7">draw</a></li>
		<li><a href="./versions/2.2091/GravityEffectSprite.cpp#L9">updateSpritesColor</a></li>
		<li><a href="./versions/2.2091/GravityEffectSprite.cpp#L22">init</a></li>
	</ul>
</details>
<details>
	<summary> <b>LevelEditorScene</b>  (5)</summary>
	<ul>
		<li><a href="./versions/2.2091/LevelEditorScene.cpp#L11">spawnNodeSort</a></li>
		<li><a href="./versions/2.2091/LevelEditorScene.cpp#L15">triggerCompEffect</a></li>
		<li><a href="./versions/2.2091/LevelEditorScene.cpp#L31">forceShowSelectedObjects</a></li>
		<li><a href="./versions/2.2091/LevelEditorScene.cpp#L60">updateToggledGroups</a></li>
		<li><a href="./versions/2.2091/LevelEditorScene.cpp#L87">updateVisibility</a></li>
	</ul>
</details>
<details>
	<summary> <b>PlayerFireBoostSprite ✔️</b>  (4)</summary>
	<ul>
		<li><a href="./versions/2.2091/PlayerFireBoostSprite.cpp#L5">init</a></li>
		<li><a href="./versions/2.2091/PlayerFireBoostSprite.cpp#L15">loopFireAnimation</a></li>
		<li><a href="./versions/2.2091/PlayerFireBoostSprite.cpp#L28">animateFireIn</a></li>
		<li><a href="./versions/2.2091/PlayerFireBoostSprite.cpp#L41">animateFireOut</a></li>
	</ul>
</details>
<details>
	<summary> <b>PlayerObject</b>  (205)</summary>
	<ul>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L48">getOrientedBox</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L54">getObjectRotation</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L62">boxCompMin</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L71">boxCompMax</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L80">boxCompMinX</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L89">boxCompMaxX</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L98">setScaleX</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L103">setScaleY</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L108">setScale</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L113">setVisible</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L119">setRotation</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L124">setOpacity</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L140">setFlipY</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L144">getRealPosition</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L149">deactivateParticle</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L157">stopBurstEffect</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L162">setColor</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L171">setFlipX</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L182">spawnCircle</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L205">getFramesForStreak</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L217">getFrameTimeForStreak</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L227">getSettingsForStreak</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L369">getSettingsForStreak</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L374">updateStreakSettings</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L385">SquareDistance</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L390">togglePlatformerMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L395">addAllParticles</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L410">removeAllParticles</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L421">updateStreakBlend</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L438">updateStreaks</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L449">setYVelocity</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L459">getYVelocity</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L464">addToYVelocity</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L469">getCurrentXVelocity</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L477">updateEffects</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L482">getOldPosition</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L499">resetAllParticles</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L508">stopParticles</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L517">incrementJumps</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L525">exitPlatformerAnimateJump</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L548">stopPlatformerJumpAnimation</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L566">stopRotation</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L574">handlePlayerCommand</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L583">resetCollisionLog</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L605">storeCollision</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L635">testForMoving</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L665">isBoostValid</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L687">getModifiedSlopeYVel</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L699">performSlideCheck</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L738">updateSlopeYVelocity</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L743">resetCollisionValues</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L751">updateLastGroundObject</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L762">updateCollideBottom</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L781">updateCollideTop</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L800">updateCollideLeft</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L817">updateCollideRight</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L834">snapRotation360</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L852">limitDashRotation</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L886">playSpawnEffect</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L920">spawnCircle2</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L939">spawnPortalCircle</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L962">spawnDualCircle</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L988">removePlacedCheckpoint</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L997">buttonDown</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1006">createFadeOutDartStreak</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1024">gameEventTriggered</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1030">flipMod</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1042">checkSnapJumpToObject</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1121">updateCollide</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1150">reverseMod</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1164">runBallRotation</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1203">runBallRotation2</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1231">playerIsFalling</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1244">playerIsFallingBugged</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1258">playerIsMovingUp</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1266">canStickToGround</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1271">isFlying</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1276">convertToClosestRotation</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1313">runNormalRotation</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1331">runNormalRotation</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1336">runRotateAction</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1352">updateShipRotation</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1460">updateSlopeRotation</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1474">getActiveMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1485">disableSwingFire</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1497">levelFlipping</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1509">resetStreak</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1523">playBurstEffect</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1540">isInNormalMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1545">animatePlatformerJump</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1599">updatePlayerArt</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1655">rotateGameplayOnly</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1661">isInBasicMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1666">destroyFromHitHead</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1674">setSecondColor</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1682">flashPlayer</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1695">playSpiderDashEffect</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1812">getSecondColor</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1817">enableCustomGlowColor</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1823">disableCustomGlowColor</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1828">updatePlayerSpriteExtra</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1840">updateShipSpriteExtra</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1851">toggleGhostEffect</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1897">playBumpEffect</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1936">pushPlayer</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1941">updatePlayerForce</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1964">updateStaticForce</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1995">fadeOutStreak2</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2010">deactivateStreak</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2022">levelWillFlip</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2028">stopStreak2</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2039">isSafeFlip</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2045">isSafeSpiderFlip</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2054">isSafeMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2060">isSafeHeadTest</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2071">pushDown</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2081">specialGroundHit</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2091">updatePlayerScale</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2098">resetPlayerIcon</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2133">placeStreakPoint</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2147">toggleVisibility</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2184">levelFlipFinished</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2204">doReversePlayer</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2239">reversePlayer</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2259">playerTeleported</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2266">usingWallLimitedMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2271">updateCheckpointMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2276">removePendingCheckpoint</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2288">updateJumpVariables</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2304">logValues</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2309">gravityUp</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2315">gravityDown</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2321">speedUp</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2327">speedDown</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2333">yStartUp</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2339">yStartDown</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2345">updateSwingFire</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2365">flipGravity</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2424">hardFlipGravity</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2430">didHitHead</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2447">updateInternalActions</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2461">redirectDash</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2496">rotateGameplay</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2574">modeDidChange</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2580">playingEndEffect</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2586">propellPlayer</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2616">boostPlayer</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2642">updatePlayerFrame</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2665">updatePlayerRollFrame</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2686">updatePlayerSwingFrame</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2705">updatePlayerDartFrame</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2724">updatePlayerShipFrame</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2743">updatePlayerJetpackFrame</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2762">updatePlayerBirdFrame</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2783">playDynamicSpiderRun</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2806">stopDashing</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2896">playerDestroyed</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2924">hitGround</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3046">hitGroundNoJump</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3059">toggleRobotMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3112">switchedToMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3129">toggleSpiderMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3183">toggleFlyMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3250">toggleBirdMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3303">toggleSwingMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3369">toggleDartMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3438">toggleRollMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3475">updateRobotAnimationSpeed</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3516">updateTimeMod</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3556">copyAttributes</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3582">spawnFromPlayer</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3623">updateStateVariables</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3638">resetStateVariables</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3653">resetTouchedRings</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3672">createRobot</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3713">updatePlayerRobotFrame</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3718">createSpider</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3763">updatePlayerSpiderFrame</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3768">preCollision</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3813">preSlopeCollision</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3948">collidedWithSlopeInternal</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4428">unrotateGameplayObject</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4448">unrotatePreSlopeObjects</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4455">rotateGameplayObject</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4481">rotatePreSlopeObjects</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4487">handleRotatedCollisionInternal</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4510">handleRotatedObjectCollision</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4518">collidedWithObject</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4526">collidedWithObject</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4531">handleRotatedSlopeCollision</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4536">collidedWithSlope</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4548">spiderTestJumpInternal</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4913">spiderTestJump</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4933">bumpPlayer</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4976">touchedObject</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L5022">switchedDirTo</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L5062">releaseButton</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L5103">releaseAllButtons</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L5111">lockPlayer</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L5128">disablePlayerControls</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L5142">string getFrameForStreak</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L5155">setupStreak</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L5243">create</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L5265">ringJump</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L5547">playCompleteEffect</a></li>
	</ul>
</details>
<details>
	<summary> <b>PlayScene</b>  (2)</summary>
	<ul>
		<li><a href="./versions/2.2091/PlayScene.cpp#L11">screenFlipObject</a></li>
		<li><a href="./versions/2.2091/PlayScene.cpp#L64">spawnFirework</a></li>
	</ul>
</details>
<details>
        <summary> <b>Other</b> (1)</summary>
        <ul>
            <li><a href="./versions/2.2091/CustomFunctions.h">CustomFunctions</a></li>
        </ul>
    </details>
    
### 2.2081

<details>
	<summary> <b>AnimatedShopKeeper ✔️</b>  (5)</summary>
	<ul>
		<li><a href="./versions/2.2081/AnimatedShopKeeper.cpp#L5">init</a></li>
		<li><a href="./versions/2.2081/AnimatedShopKeeper.cpp#L29">create</a></li>
		<li><a href="./versions/2.2081/AnimatedShopKeeper.cpp#L43">startAnimating</a></li>
		<li><a href="./versions/2.2081/AnimatedShopKeeper.cpp#L48">playReactAnimation</a></li>
		<li><a href="./versions/2.2081/AnimatedShopKeeper.cpp#L64">animationFinished</a></li>
	</ul>
</details>
<details>
	<summary> <b>AudioEffectsLayer</b>  (1)</summary>
	<ul>
		<li><a href="./versions/2.2081/AudioEffectsLayer.cpp#L13">audioStep</a></li>
	</ul>
</details>
<details>
	<summary> <b>CCCircleWave ✔️</b>  (11)</summary>
	<ul>
		<li><a href="./versions/2.2081/CCCircleWave.cpp#L5">updatePosition</a></li>
		<li><a href="./versions/2.2081/CCCircleWave.cpp#L10">~CCCircleWave</a></li>
		<li><a href="./versions/2.2081/CCCircleWave.cpp#L15">setPosition</a></li>
		<li><a href="./versions/2.2081/CCCircleWave.cpp#L26">draw</a></li>
		<li><a href="./versions/2.2081/CCCircleWave.cpp#L54">removeMeAndCleanup</a></li>
		<li><a href="./versions/2.2081/CCCircleWave.cpp#L62">baseSetup</a></li>
		<li><a href="./versions/2.2081/CCCircleWave.cpp#L76">init</a></li>
		<li><a href="./versions/2.2081/CCCircleWave.cpp#L118">create</a></li>
		<li><a href="./versions/2.2081/CCCircleWave.cpp#L131">create</a></li>
		<li><a href="./versions/2.2081/CCCircleWave.cpp#L136">followObject</a></li>
		<li><a href="./versions/2.2081/CCCircleWave.cpp#L150">updateTweenAction</a></li>
	</ul>
</details>
<details>
	<summary> <b>EditorUI</b>  (2)</summary>
	<ul>
		<li><a href="./versions/2.2081/EditorUI.cpp#L6">deselectObject</a></li>
		<li><a href="./versions/2.2081/EditorUI.cpp#L25">deselectObject</a></li>
	</ul>
</details>
<details>
	<summary> <b>GameLevelManager</b>  (2)</summary>
	<ul>
		<li><a href="./versions/2.2081/GameLevelManager.cpp#L5">string gen_random</a></li>
		<li><a href="./versions/2.2081/GameLevelManager.cpp#L27">downloadLevel</a></li>
	</ul>
</details>
<details>
	<summary> <b>GJBaseGameLayer</b>  (7)</summary>
	<ul>
		<li><a href="./versions/2.2081/GJBaseGameLayer.cpp#L13">bumpPlayer</a></li>
		<li><a href="./versions/2.2081/GJBaseGameLayer.cpp#L38">collisionCheckObjects</a></li>
		<li><a href="./versions/2.2081/GJBaseGameLayer.cpp#L462">createBackground</a></li>
		<li><a href="./versions/2.2081/GJBaseGameLayer.cpp#L531">objectIntersectsCircle</a></li>
		<li><a href="./versions/2.2081/GJBaseGameLayer.cpp#L557">playerCircleCollision</a></li>
		<li><a href="./versions/2.2081/GJBaseGameLayer.cpp#L568">playerIntersectsCircle</a></li>
		<li><a href="./versions/2.2081/GJBaseGameLayer.cpp#L580">updateCameraBGArt</a></li>
	</ul>
</details>
<details>
	<summary> <b>GJFlyGroundLayer ✔️</b>  (1)</summary>
	<ul>
		<li><a href="./versions/2.2081/GJFlyGroundLayer.cpp#L5">init</a></li>
	</ul>
</details>
<details>
	<summary> <b>GJGroundLayer ✔️</b>  (23)</summary>
	<ul>
		<li><a href="./versions/2.2081/GJGroundLayer.cpp#L10">showGround</a></li>
		<li><a href="./versions/2.2081/GJGroundLayer.cpp#L15">fadeOutGround</a></li>
		<li><a href="./versions/2.2081/GJGroundLayer.cpp#L20">fadeInFinished</a></li>
		<li><a href="./versions/2.2081/GJGroundLayer.cpp#L25">draw</a></li>
		<li><a href="./versions/2.2081/GJGroundLayer.cpp#L27">fadeInGround</a></li>
		<li><a href="./versions/2.2081/GJGroundLayer.cpp#L41">toggleVisible01</a></li>
		<li><a href="./versions/2.2081/GJGroundLayer.cpp#L53">toggleVisible02</a></li>
		<li><a href="./versions/2.2081/GJGroundLayer.cpp#L66">loadGroundSprites</a></li>
		<li><a href="./versions/2.2081/GJGroundLayer.cpp#L102">updateGroundPos</a></li>
		<li><a href="./versions/2.2081/GJGroundLayer.cpp#L108">updateGround01Color</a></li>
		<li><a href="./versions/2.2081/GJGroundLayer.cpp#L120">updateGround02Color</a></li>
		<li><a href="./versions/2.2081/GJGroundLayer.cpp#L134">createLine</a></li>
		<li><a href="./versions/2.2081/GJGroundLayer.cpp#L172">init</a></li>
		<li><a href="./versions/2.2081/GJGroundLayer.cpp#L259">create</a></li>
		<li><a href="./versions/2.2081/GJGroundLayer.cpp#L272">updateGroundWidth</a></li>
		<li><a href="./versions/2.2081/GJGroundLayer.cpp#L305">updateLineBlend</a></li>
		<li><a href="./versions/2.2081/GJGroundLayer.cpp#L318">hideShadows</a></li>
		<li><a href="./versions/2.2081/GJGroundLayer.cpp#L327">updateShadows</a></li>
		<li><a href="./versions/2.2081/GJGroundLayer.cpp#L336">scaleGround</a></li>
		<li><a href="./versions/2.2081/GJGroundLayer.cpp#L350">updateShadowXPos</a></li>
		<li><a href="./versions/2.2081/GJGroundLayer.cpp#L365">deactivateGround</a></li>
		<li><a href="./versions/2.2081/GJGroundLayer.cpp#L371">positionGround</a></li>
		<li><a href="./versions/2.2081/GJGroundLayer.cpp#L376">getGroundY</a></li>
	</ul>
</details>
<details>
	<summary> <b>HardStreak</b>  (13)</summary>
	<ul>
		<li><a href="./versions/2.2081/HardStreak.cpp#L5">~HardStreak</a></li>
		<li><a href="./versions/2.2081/HardStreak.cpp#L10">scheduleAutoUpdate</a></li>
		<li><a href="./versions/2.2081/HardStreak.cpp#L15">reset</a></li>
		<li><a href="./versions/2.2081/HardStreak.cpp#L21">stopStroke</a></li>
		<li><a href="./versions/2.2081/HardStreak.cpp#L28">clearBehindXPos</a></li>
		<li><a href="./versions/2.2081/HardStreak.cpp#L37">clearAboveXPos</a></li>
		<li><a href="./versions/2.2081/HardStreak.cpp#L46">normalizeAngle</a></li>
		<li><a href="./versions/2.2081/HardStreak.cpp#L54">quadCornerOffset</a></li>
		<li><a href="./versions/2.2081/HardStreak.cpp#L66">addPoint</a></li>
		<li><a href="./versions/2.2081/HardStreak.cpp#L73">updateStroke</a></li>
		<li><a href="./versions/2.2081/HardStreak.cpp#L207">resumeStroke</a></li>
		<li><a href="./versions/2.2081/HardStreak.cpp#L212">firstSetup</a></li>
		<li><a href="./versions/2.2081/HardStreak.cpp#L221">init</a></li>
	</ul>
</details>
<details>
	<summary> <b>LevelEditorScene</b>  (2)</summary>
	<ul>
		<li><a href="./versions/2.2081/LevelEditorScene.cpp#L5">addObjectFromVector</a></li>
		<li><a href="./versions/2.2081/LevelEditorScene.cpp#L26">updateVisibility</a></li>
	</ul>
</details>
<details>
	<summary> <b>LevelInfoScene</b>  (6)</summary>
	<ul>
		<li><a href="./versions/2.2081/LevelInfoScene.cpp#L7">loadLevelStep</a></li>
		<li><a href="./versions/2.2081/LevelInfoScene.cpp#L24">onPlay</a></li>
		<li><a href="./versions/2.2081/LevelInfoScene.cpp#L169">playStep2</a></li>
		<li><a href="./versions/2.2081/LevelInfoScene.cpp#L188">playStep3</a></li>
		<li><a href="./versions/2.2081/LevelInfoScene.cpp#L205">playStep4</a></li>
		<li><a href="./versions/2.2081/LevelInfoScene.cpp#L219">showSongWarning</a></li>
	</ul>
</details>
<details>
	<summary> <b>ObjectToolbox</b>  (1)</summary>
	<ul>
		<li><a href="./versions/2.2081/ObjectToolbox.cpp#L8">init</a></li>
	</ul>
</details>
<details>
	<summary> <b>PlayerObject</b>  (217)</summary>
	<ul>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L48">getOrientedBox</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L54">getObjectRotation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L62">boxCompMin</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L71">boxCompMax</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L80">boxCompMinX</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L89">boxCompMaxX</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L98">setScaleX</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L103">setScaleY</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L108">setScale</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L113">setVisible</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L119">setRotation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L124">setOpacity</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L140">setFlipY</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L144">getRealPosition</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L149">deactivateParticle</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L157">stopBurstEffect</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L162">setColor</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L171">setFlipX</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L182">spawnCircle</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L205">getFramesForStreak</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L217">getFrameTimeForStreak</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L227">getSettingsForStreak</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L369">getSettingsForStreak</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L374">updateStreakSettings</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L385">SquareDistance</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L390">togglePlatformerMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L395">addAllParticles</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L410">removeAllParticles</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L421">updateStreakBlend</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L438">updateStreaks</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L449">setYVelocity</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L459">getYVelocity</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L464">addToYVelocity</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L469">getCurrentXVelocity</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L477">updateSpecial</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L488">updateEffects</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L493">getOldPosition</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L510">resetAllParticles</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L519">stopParticles</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L528">incrementJumps</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L536">exitPlatformerAnimateJump</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L559">stopPlatformerJumpAnimation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L577">stopRotation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L585">handlePlayerCommand</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L594">resetCollisionLog</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L616">storeCollision</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L646">testForMoving</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L676">isBoostValid</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L698">getModifiedSlopeYVel</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L710">performSlideCheck</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L749">updateSlopeYVelocity</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L754">resetCollisionValues</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L762">updateLastGroundObject</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L773">updateCollideBottom</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L792">updateCollideTop</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L811">updateCollideLeft</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L828">updateCollideRight</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L845">snapRotation360</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L863">limitDashRotation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L892">updateDashAnimation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L924">playSpawnEffect</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L958">spawnCircle2</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L977">spawnPortalCircle</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1000">spawnScaleCircle</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1040">spawnDualCircle</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1066">removePlacedCheckpoint</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1075">buttonDown</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1084">createFadeOutDartStreak</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1102">gameEventTriggered</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1108">flipMod</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1120">checkSnapJumpToObject</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1199">updateCollide</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1228">reverseMod</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1242">runBallRotation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1281">runBallRotation2</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1309">playerIsFalling</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1322">playerIsFallingBugged</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1336">playerIsMovingUp</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1344">canStickToGround</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1349">isFlying</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1354">convertToClosestRotation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1391">runNormalRotation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1409">runNormalRotation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1414">runRotateAction</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1430">updateShipRotation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1532">updateRotation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1565">updateSlopeRotation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1582">updateRotation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1622">getActiveMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1633">disableSwingFire</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1645">levelFlipping</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1657">resetStreak</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1671">playBurstEffect</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1688">isInNormalMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1693">animatePlatformerJump</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1747">updatePlayerArt</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1803">rotateGameplayOnly</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1809">isInBasicMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1814">destroyFromHitHead</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1822">setSecondColor</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1830">flashPlayer</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1843">playSpiderDashEffect</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1960">getSecondColor</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1965">enableCustomGlowColor</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1971">disableCustomGlowColor</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1976">updatePlayerSpriteExtra</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1988">updateShipSpriteExtra</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1999">toggleGhostEffect</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2045">playBumpEffect</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2084">pushPlayer</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2089">updatePlayerForce</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2112">updateStaticForce</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2143">fadeOutStreak2</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2158">deactivateStreak</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2170">levelWillFlip</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2176">stopStreak2</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2183">activateStreak</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2203">isSafeFlip</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2209">isSafeSpiderFlip</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2218">isSafeMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2224">isSafeHeadTest</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2235">pushDown</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2245">specialGroundHit</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2255">updatePlayerScale</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2262">resetPlayerIcon</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2297">placeStreakPoint</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2311">toggleVisibility</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2348">levelFlipFinished</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2368">doReversePlayer</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2403">reversePlayer</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2423">playerTeleported</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2430">usingWallLimitedMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2435">updateCheckpointMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2440">removePendingCheckpoint</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2452">updateJumpVariables</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2468">logValues</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2473">gravityUp</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2479">gravityDown</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2485">speedUp</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2491">speedDown</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2497">yStartUp</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2503">yStartDown</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2509">updateSwingFire</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2529">flipGravity</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2588">hardFlipGravity</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2594">didHitHead</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2611">updateInternalActions</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2616">updateDashArt</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2718">redirectDash</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2753">startDashing</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2908">rotateGameplay</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2986">modeDidChange</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2992">playingEndEffect</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2998">propellPlayer</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3028">boostPlayer</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3054">updatePlayerFrame</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3077">updatePlayerRollFrame</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3098">updatePlayerSwingFrame</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3117">updatePlayerDartFrame</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3136">updatePlayerShipFrame</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3155">updatePlayerJetpackFrame</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3174">updatePlayerBirdFrame</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3195">playDynamicSpiderRun</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3218">stopDashing</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3308">playerDestroyed</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3336">hitGround</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3458">hitGroundNoJump</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3471">toggleRobotMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3524">switchedToMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3541">toggleSpiderMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3595">toggleFlyMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3662">toggleBirdMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3715">toggleSwingMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3781">toggleDartMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3850">toggleRollMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3887">updateRobotAnimationSpeed</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3927">togglePlayerScale</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4028">updateTimeMod</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4068">copyAttributes</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4094">spawnFromPlayer</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4135">updateStateVariables</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4150">resetStateVariables</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4165">resetTouchedRings</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4184">createRobot</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4225">updatePlayerRobotFrame</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4230">createSpider</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4275">updatePlayerSpiderFrame</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4280">preCollision</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4325">preSlopeCollision</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4460">collidedWithSlopeInternal</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4940">unrotateGameplayObject</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4960">unrotatePreSlopeObjects</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4967">rotateGameplayObject</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4993">rotatePreSlopeObjects</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4999">handleRotatedCollisionInternal</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5022">handleRotatedObjectCollision</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5030">collidedWithObject</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5038">collidedWithObject</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5043">handleRotatedSlopeCollision</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5048">collidedWithSlope</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5060">spiderTestJumpInternal</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5425">spiderTestJump</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5450">updateJump</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5861">bumpPlayer</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5904">touchedObject</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5950">switchedDirTo</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5990">releaseButton</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L6031">releaseAllButtons</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L6039">lockPlayer</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L6056">disablePlayerControls</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L6070">string getFrameForStreak</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L6083">setupStreak</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L6171">create</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L6185">update</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L6519">addToTouchedRings</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L6538">ringJump</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L6820">playCompleteEffect</a></li>
	</ul>
</details>
<details>
	<summary> <b>PlayScene</b>  (3)</summary>
	<ul>
		<li><a href="./versions/2.2081/PlayScene.cpp#L8">circleWaveWillBeRemoved</a></li>
		<li><a href="./versions/2.2081/PlayScene.cpp#L13">getRelativeModNew</a></li>
		<li><a href="./versions/2.2081/PlayScene.cpp#L33">updateVisibility</a></li>
	</ul>
</details>
<details>
	<summary> <b>RingObject</b>  (2)</summary>
	<ul>
		<li><a href="./versions/2.2081/RingObject.cpp#L3">powerOnObject</a></li>
		<li><a href="./versions/2.2081/RingObject.cpp#L16">spawnCircle</a></li>
	</ul>
</details>
<details>
        <summary> <b>Other</b> (1)</summary>
        <ul>
            <li><a href="./versions/2.2081/CustomFunctions.h">CustomFunctions</a></li>
        </ul>
    </details>
    

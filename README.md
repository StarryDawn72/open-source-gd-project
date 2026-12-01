
<p align="center">
  <img src="banner.png" alt="Logo">
</p>

<h1 align="center">Manually verified reconstructions of Geometry Dash functions for modders</h1>

Welcome to the Open Source Geometry Dash Project. This is (hopefully) what I plan to be the most reliable source of information for reverse-engineered function implementations. Basically, I like wasting hours of my spare time and making myself suffer just so I can help the GD modding community.

## Verified for accuracy

Complex functions are verified by overriding the original and testing the behavior in-game.

*Note: if you see member variables that don't exist in the Geode bindings, that's because some of were renamed. A list of them can be found in [the markdown file](./RENAMED_BINDINGS.md)*.

## Information

- Game versions: 2.2081, 2.2091
- Software used for reversing: [Hex-Rays IDA Professional 9.5](https://hex-rays.com/ida-pro) with [BromaIDA for symbols](https://github.com/Stazzical/BromaIDA)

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
	<summary> <b>LevelEditorScene</b>  (3)</summary>
	<ul>
		<li><a href="./versions/2.2091/LevelEditorScene.cpp#L11">triggerCompEffect</a></li>
		<li><a href="./versions/2.2091/LevelEditorScene.cpp#L27">forceShowSelectedObjects</a></li>
		<li><a href="./versions/2.2091/LevelEditorScene.cpp#L56">updateVisibility</a></li>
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
		<li><a href="./versions/2.2091/PlayerObject.cpp#L207">getFramesForStreak</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L219">getFrameTimeForStreak</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L229">getSettingsForStreak</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L371">getSettingsForStreak</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L376">updateStreakSettings</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L387">SquareDistance</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L392">togglePlatformerMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L397">addAllParticles</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L412">removeAllParticles</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L423">updateStreakBlend</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L440">updateStreaks</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L451">setYVelocity</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L461">getYVelocity</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L466">addToYVelocity</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L471">getCurrentXVelocity</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L479">updateEffects</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L484">getOldPosition</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L501">resetAllParticles</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L510">stopParticles</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L519">incrementJumps</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L527">exitPlatformerAnimateJump</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L550">stopPlatformerJumpAnimation</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L568">stopRotation</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L576">handlePlayerCommand</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L585">resetCollisionLog</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L607">storeCollision</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L637">testForMoving</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L667">isBoostValid</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L689">getModifiedSlopeYVel</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L701">performSlideCheck</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L740">updateSlopeYVelocity</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L745">resetCollisionValues</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L753">updateLastGroundObject</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L764">updateCollideBottom</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L783">updateCollideTop</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L802">updateCollideLeft</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L819">updateCollideRight</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L836">snapRotation360</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L854">limitDashRotation</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L888">playSpawnEffect</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L922">spawnCircle2</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L941">spawnPortalCircle</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L964">spawnDualCircle</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L990">removePlacedCheckpoint</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L999">buttonDown</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1008">createFadeOutDartStreak</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1026">gameEventTriggered</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1032">flipMod</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1044">checkSnapJumpToObject</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1123">updateCollide</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1152">reverseMod</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1166">runBallRotation</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1205">runBallRotation2</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1233">playerIsFalling</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1246">playerIsFallingBugged</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1260">playerIsMovingUp</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1268">canStickToGround</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1273">isFlying</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1278">convertToClosestRotation</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1315">runNormalRotation</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1333">runNormalRotation</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1338">runRotateAction</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1354">updateShipRotation</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1462">updateSlopeRotation</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1476">getActiveMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1487">disableSwingFire</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1499">levelFlipping</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1511">resetStreak</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1525">playBurstEffect</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1542">isInNormalMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1547">animatePlatformerJump</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1601">updatePlayerArt</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1657">rotateGameplayOnly</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1663">isInBasicMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1668">destroyFromHitHead</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1676">setSecondColor</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1684">flashPlayer</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1697">playSpiderDashEffect</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1814">getSecondColor</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1819">enableCustomGlowColor</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1825">disableCustomGlowColor</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1830">updatePlayerSpriteExtra</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1842">updateShipSpriteExtra</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1853">toggleGhostEffect</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1899">playBumpEffect</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1938">pushPlayer</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1943">updatePlayerForce</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1966">updateStaticForce</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L1997">fadeOutStreak2</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2012">deactivateStreak</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2024">levelWillFlip</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2030">stopStreak2</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2041">isSafeFlip</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2047">isSafeSpiderFlip</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2056">isSafeMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2062">isSafeHeadTest</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2073">pushDown</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2083">specialGroundHit</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2093">updatePlayerScale</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2100">resetPlayerIcon</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2135">placeStreakPoint</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2149">toggleVisibility</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2186">levelFlipFinished</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2206">doReversePlayer</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2241">reversePlayer</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2261">playerTeleported</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2268">usingWallLimitedMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2273">updateCheckpointMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2278">removePendingCheckpoint</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2290">updateJumpVariables</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2306">logValues</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2311">gravityUp</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2317">gravityDown</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2323">speedUp</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2329">speedDown</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2335">yStartUp</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2341">yStartDown</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2347">updateSwingFire</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2367">flipGravity</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2426">hardFlipGravity</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2432">didHitHead</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2449">updateInternalActions</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2463">redirectDash</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2498">rotateGameplay</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2576">modeDidChange</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2582">playingEndEffect</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2588">propellPlayer</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2618">boostPlayer</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2644">updatePlayerFrame</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2667">updatePlayerRollFrame</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2688">updatePlayerSwingFrame</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2707">updatePlayerDartFrame</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2726">updatePlayerShipFrame</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2745">updatePlayerJetpackFrame</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2764">updatePlayerBirdFrame</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2785">playDynamicSpiderRun</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2808">stopDashing</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2898">playerDestroyed</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L2926">hitGround</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3048">hitGroundNoJump</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3061">toggleRobotMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3114">switchedToMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3131">toggleSpiderMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3185">toggleFlyMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3252">toggleBirdMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3305">toggleSwingMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3371">toggleDartMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3440">toggleRollMode</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3477">updateRobotAnimationSpeed</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3524">updateTimeMod</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3564">copyAttributes</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3590">spawnFromPlayer</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3631">updateStateVariables</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3646">resetStateVariables</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3661">resetTouchedRings</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3680">createRobot</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3721">updatePlayerRobotFrame</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3726">createSpider</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3771">updatePlayerSpiderFrame</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3776">preCollision</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3821">preSlopeCollision</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L3956">collidedWithSlopeInternal</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4437">unrotateGameplayObject</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4457">unrotatePreSlopeObjects</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4464">rotateGameplayObject</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4490">rotatePreSlopeObjects</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4496">handleRotatedCollisionInternal</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4519">handleRotatedObjectCollision</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4527">collidedWithObject</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4535">collidedWithObject</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4540">handleRotatedSlopeCollision</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4545">collidedWithSlope</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4557">spiderTestJumpInternal</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4922">spiderTestJump</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4942">bumpPlayer</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L4985">touchedObject</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L5031">switchedDirTo</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L5071">releaseButton</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L5112">releaseAllButtons</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L5120">lockPlayer</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L5137">disablePlayerControls</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L5151">string getFrameForStreak</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L5164">setupStreak</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L5252">create</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L5274">ringJump</a></li>
		<li><a href="./versions/2.2091/PlayerObject.cpp#L5556">playCompleteEffect</a></li>
	</ul>
</details>
<details>
	<summary> <b>PlayScene</b>  (1)</summary>
	<ul>
		<li><a href="./versions/2.2091/PlayScene.cpp#L11">screenFlipObject</a></li>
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
		<li><a href="./versions/2.2081/PlayerObject.cpp#L207">getFramesForStreak</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L219">getFrameTimeForStreak</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L229">getSettingsForStreak</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L371">getSettingsForStreak</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L376">updateStreakSettings</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L387">SquareDistance</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L392">togglePlatformerMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L397">addAllParticles</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L412">removeAllParticles</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L423">updateStreakBlend</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L440">updateStreaks</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L451">setYVelocity</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L461">getYVelocity</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L466">addToYVelocity</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L471">getCurrentXVelocity</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L479">updateSpecial</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L490">updateEffects</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L495">getOldPosition</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L512">resetAllParticles</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L521">stopParticles</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L530">incrementJumps</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L538">exitPlatformerAnimateJump</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L561">stopPlatformerJumpAnimation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L579">stopRotation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L587">handlePlayerCommand</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L596">resetCollisionLog</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L618">storeCollision</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L648">testForMoving</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L678">isBoostValid</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L700">getModifiedSlopeYVel</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L712">performSlideCheck</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L751">updateSlopeYVelocity</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L756">resetCollisionValues</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L764">updateLastGroundObject</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L775">updateCollideBottom</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L794">updateCollideTop</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L813">updateCollideLeft</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L830">updateCollideRight</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L847">snapRotation360</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L865">limitDashRotation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L894">updateDashAnimation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L926">playSpawnEffect</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L960">spawnCircle2</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L979">spawnPortalCircle</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1002">spawnScaleCircle</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1042">spawnDualCircle</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1068">removePlacedCheckpoint</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1077">buttonDown</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1086">createFadeOutDartStreak</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1104">gameEventTriggered</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1110">flipMod</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1122">checkSnapJumpToObject</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1201">updateCollide</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1230">reverseMod</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1244">runBallRotation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1283">runBallRotation2</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1311">playerIsFalling</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1324">playerIsFallingBugged</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1338">playerIsMovingUp</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1346">canStickToGround</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1351">isFlying</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1356">convertToClosestRotation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1393">runNormalRotation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1411">runNormalRotation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1416">runRotateAction</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1432">updateShipRotation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1534">updateRotation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1567">updateSlopeRotation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1584">updateRotation</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1624">getActiveMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1635">disableSwingFire</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1647">levelFlipping</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1659">resetStreak</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1673">playBurstEffect</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1690">isInNormalMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1695">animatePlatformerJump</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1749">updatePlayerArt</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1805">rotateGameplayOnly</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1811">isInBasicMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1816">destroyFromHitHead</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1824">setSecondColor</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1832">flashPlayer</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1845">playSpiderDashEffect</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1962">getSecondColor</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1967">enableCustomGlowColor</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1973">disableCustomGlowColor</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1978">updatePlayerSpriteExtra</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L1990">updateShipSpriteExtra</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2001">toggleGhostEffect</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2047">playBumpEffect</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2086">pushPlayer</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2091">updatePlayerForce</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2114">updateStaticForce</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2145">fadeOutStreak2</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2160">deactivateStreak</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2172">levelWillFlip</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2178">stopStreak2</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2185">activateStreak</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2205">isSafeFlip</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2211">isSafeSpiderFlip</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2220">isSafeMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2226">isSafeHeadTest</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2237">pushDown</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2247">specialGroundHit</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2257">updatePlayerScale</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2264">resetPlayerIcon</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2299">placeStreakPoint</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2313">toggleVisibility</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2350">levelFlipFinished</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2370">doReversePlayer</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2405">reversePlayer</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2425">playerTeleported</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2432">usingWallLimitedMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2437">updateCheckpointMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2442">removePendingCheckpoint</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2454">updateJumpVariables</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2470">logValues</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2475">gravityUp</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2481">gravityDown</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2487">speedUp</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2493">speedDown</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2499">yStartUp</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2505">yStartDown</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2511">updateSwingFire</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2531">flipGravity</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2590">hardFlipGravity</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2596">didHitHead</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2613">updateInternalActions</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2618">updateDashArt</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2720">redirectDash</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2755">startDashing</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2910">rotateGameplay</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2988">modeDidChange</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L2994">playingEndEffect</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3000">propellPlayer</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3030">boostPlayer</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3056">updatePlayerFrame</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3079">updatePlayerRollFrame</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3100">updatePlayerSwingFrame</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3119">updatePlayerDartFrame</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3138">updatePlayerShipFrame</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3157">updatePlayerJetpackFrame</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3176">updatePlayerBirdFrame</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3197">playDynamicSpiderRun</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3220">stopDashing</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3310">playerDestroyed</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3338">hitGround</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3460">hitGroundNoJump</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3473">toggleRobotMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3526">switchedToMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3543">toggleSpiderMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3597">toggleFlyMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3664">toggleBirdMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3717">toggleSwingMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3783">toggleDartMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3852">toggleRollMode</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3889">updateRobotAnimationSpeed</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L3929">togglePlayerScale</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4031">updateTimeMod</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4071">copyAttributes</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4097">spawnFromPlayer</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4138">updateStateVariables</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4153">resetStateVariables</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4168">resetTouchedRings</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4187">createRobot</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4228">updatePlayerRobotFrame</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4233">createSpider</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4278">updatePlayerSpiderFrame</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4283">preCollision</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4328">preSlopeCollision</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4463">collidedWithSlopeInternal</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4944">unrotateGameplayObject</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4964">unrotatePreSlopeObjects</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4971">rotateGameplayObject</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L4997">rotatePreSlopeObjects</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5003">handleRotatedCollisionInternal</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5026">handleRotatedObjectCollision</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5034">collidedWithObject</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5042">collidedWithObject</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5047">handleRotatedSlopeCollision</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5052">collidedWithSlope</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5064">spiderTestJumpInternal</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5429">spiderTestJump</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5454">updateJump</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5863">bumpPlayer</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5906">touchedObject</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5952">switchedDirTo</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L5992">releaseButton</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L6033">releaseAllButtons</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L6041">lockPlayer</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L6058">disablePlayerControls</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L6072">string getFrameForStreak</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L6085">setupStreak</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L6173">create</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L6187">update</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L6521">addToTouchedRings</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L6540">ringJump</a></li>
		<li><a href="./versions/2.2081/PlayerObject.cpp#L6822">playCompleteEffect</a></li>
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
    

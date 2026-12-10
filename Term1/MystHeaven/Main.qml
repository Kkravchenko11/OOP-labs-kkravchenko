import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Window
import QtQuick.Effects
ApplicationWindow {
 id: win; visible: true; width: 1280; height: 768; title: "MystHeaven — Qt Quick"; color: "black"
 property var s: game.state
 property int backPage: 0
 property int fps: 0
 property int frameCount: 0
 property real animTime: 0
 property double frameStart: 0
 property string base: game.assets.toString()
 property string fxBase: base + "effects102/"
 property bool combatFx: gameplayActive && s.effects
 property bool highEffects: false
 property real animationPending: 0
 property string chargeLight: (s.exceed||0) >= 3 ? "crimson" : (s.exceed||0) === 2 ? "amber" : "gold"
 property color chargeTint: (s.exceed||0) >= 3 ? "#ff365d" : (s.exceed||0) === 2 ? "#ff963e" : "#ffd078"
 function applyScreen() { if(s.mode) win.showFullScreen(); else {win.showNormal();win.width=Math.min(s.width,Screen.desktopAvailableWidth);win.height=Math.min(s.height,Screen.desktopAvailableHeight-60)} }
 Component.onCompleted: {applyScreen(); keys.forceActiveFocus()}
 property bool gameplayActive: s.session && s.page < 0 && !s.scene && !s.inventory && !s.traveling && !s.traveling
 onGameplayActiveChanged: if (gameplayActive) Qt.callLater(function() { keys.forceActiveFocus() })
 onActiveChanged: {
     if (!active) game.ClearKeys()
     else keys.forceActiveFocus()
 }
 FrameAnimation {
    running: win.active && (win.gameplayActive || (s.scene > 0 && s.fpsCounter))
    onRunningChanged: { win.frameStart = 0; win.frameCount = 0; win.animationPending = 0 }
    onTriggered: {
        if (win.gameplayActive) {
            win.animationPending += frameTime
            if (win.animationPending >= 1/60) {
                win.animTime += win.animationPending
                win.animationPending = 0
            }
        }
        win.frameCount++
        if (win.frameStart === 0) win.frameStart = elapsedTime
        if (elapsedTime-win.frameStart >= 1) {
            win.fps = Math.round(win.frameCount/(elapsedTime-win.frameStart))
            win.frameCount = 0; win.frameStart = elapsedTime
        }
    }
 }
 component GoldButton: Button { id: goldButton; focusPolicy: Qt.NoFocus; font.pixelSize: 20; implicitWidth: 300; implicitHeight: 45; contentItem: Text {text: goldButton.text;color:goldButton.enabled?"#ead4aa":"#777"; font:goldButton.font; horizontalAlignment:Text.AlignHCenter;verticalAlignment:Text.AlignVCenter} background: Rectangle {gradient:Gradient {GradientStop{position:0;color:"#302831"} GradientStop{position:1;color:"#151218"}}
        border.color:"#a48858";radius:3} }
 component SettingRow: Row {
    spacing: 18
    property string caption: ""
    property alias controls: holder.data
    Text { width: 205; height: 38; verticalAlignment: Text.AlignVCenter; text: parent.caption; color: "#ddc7a3"; font.pixelSize: 17 }
    Item { id: holder; width: 310; height: 38 }
 }
 component SettingChoice: ComboBox {
    width: 310; height: 38; font.pixelSize: 16; focusPolicy: Qt.NoFocus
    palette.button: "#29232c"; palette.buttonText: "#ead4aa"; palette.base: "#211b25"; palette.text: "#ead4aa"; palette.highlight: "#725333"; palette.highlightedText: "#fff0d5"
 }
 function choose(row, current, desired) {
    for (var k = current; k < desired; ++k) game.Cycle(row, 1)
    for (var j = current; j > desired; --j) game.Cycle(row, -1)
    keys.forceActiveFocus()
 }
 function resolutionIndex() {
    var values = [1280,1600,1920,2560,3840]
    return Math.max(0, values.indexOf(s.width))
 }
 Item {id: keys; anchors.fill:parent; focus:true; Keys.priority: Keys.BeforeItem; Keys.onPressed: event=>{if(event.key===Qt.Key_F11&&!event.isAutoRepeat){if(win.visibility===Window.FullScreen)win.showNormal();else win.showFullScreen()}else if (!event.isAutoRepeat || event.key === Qt.Key_Up || event.key === Qt.Key_Down) game.Key(event.key,true,event.isAutoRepeat);event.accepted=true}; Keys.onReleased: event=>{if(!event.isAutoRepeat) game.Key(event.key,false,false);event.accepted=true}
 Item { id: stage; width:1000;height:600; anchors.centerIn:parent; scale:Math.min(keys.width/width,keys.height/height); clip:true
 Image {
    id: panorama
    width: 700*(s.background === "outskirts" ? 1500 : 1536)/470; height: 700
    x: -(width-1000)*Math.max(0,Math.min(1,s.camera/Math.max(1,s.worldWidth-1000)))
    y: -100+Math.max(0,Math.min(100,-(s.cameraY||0)*0.12))
    source: base+"atmosphere/"+s.background+"_sky.png"
    fillMode: Image.Stretch; smooth: false; cache: true
 }
 Image {
    x: panorama.x; y: panorama.y; width: panorama.width; height: panorama.height
    source: base + "atmosphere/" + s.background + "_sky_light.png"
    visible: win.combatFx; opacity: 0.65 + 0.2 * Math.sin(win.animTime * 2.3) + 0.08 * Math.sin(win.animTime * 9.7)
    smooth: true
 }
 Rectangle {anchors.fill:parent;gradient:Gradient {GradientStop {position:0;color:"#18060a18"} GradientStop {position:0.65;color:"#00000000"} GradientStop {position:1;color:"#50060910"}}}
 Rectangle {
    anchors.fill: parent; visible: win.combatFx
    gradient: Gradient {
        GradientStop { position: 0; color: s.level===1 ? "#24d98b45" : s.level===2 ? "#244c89ae" : s.level===3 ? "#245b263e" : "#24884262" }
        GradientStop { position: 0.7; color: "#00000000" }
        GradientStop { position: 1; color: "#18090b12" }
    }
 }
 Repeater {model:win.combatFx ? (win.highEffects ? 24 : 12) : 0;delegate:Rectangle {required property int index; x:(index*139+win.animTime*(8+index%5))%1000;y:470-((index*79+win.animTime*(7+index%4))%460);width:2+index%3;height:width;radius:width/2;color:s.level===1?"#f5b36d":s.level===2?"#9fdcfb":"#cf6e77";opacity:0.25+0.35*Math.pow(Math.sin(win.animTime+index),2)}}
 Item {
    id: verticalWorld
    width: 1000; height: 600; y: -(s.cameraY || 0); visible: s.page < 0 && !s.scene
 Item {
    id: terrainFloor
    x: 0; y: 500; width: 1000; height: 100; clip: true
    // Split the walkable ground at the exact collision gaps.
    property var spans: {
        var result = []
        var start = 0
        for (var i = 0; i < s.gaps.length; ++i) {
            var edge = Number(s.gaps[i])
            if (edge > start) result.push({start: start, end: edge})
            start = edge + 105
        }
        if (s.worldWidth > start) result.push({start: start, end: s.worldWidth})
        return result
    }
    Repeater {
        model: (terrainFloor.spans).length
        delegate: Item {
            required property int index; property var entry: (terrainFloor.spans)[index]
            property real worldLeft: Math.max(entry.start, s.camera)
            property real worldRight: Math.min(entry.end, s.camera + 1000)
            x: worldLeft - s.camera; width: Math.max(0, worldRight - worldLeft)
            height: 100; clip: true; visible: width > 0
            Image {
                x: -((parent.worldLeft % 512 + 512) % 512)
                width: 1536; height: 100
                source: base + "terrain/" + s.background + "_floor.png"
                fillMode: Image.Tile; smooth: false
            }
        }
    }
}
 Item {
    visible: win.combatFx
    x: 0; y: 295; width: 1000; height: 205; clip: true
    Repeater {
        model: win.combatFx ? (win.highEffects ? 5 : 3) : 0
        delegate: Image {
            required property int index
            x: ((index * 347 + win.animTime * (9 + index * 2) - s.camera * 0.27) % 1600 + 1600) % 1600 - 540
            y: 25 + index * 23; width: 620; height: 100
            source: base + "atmosphere/mist.png"; opacity: s.level === 2 ? 0.72 : 0.47; smooth: true
        }
    }
 }
 Repeater {model: (s.gaps).length;delegate:Rectangle {required property int index; property var entry: (s.gaps)[index];x:entry-s.camera;y:500;width:105;height:100;gradient:Gradient {GradientStop {position:0;color:"#130e16"} GradientStop {position:1;color:"#050408"}}}}
 // Background structural supports: collision surfaces are unchanged.
 Repeater {
    model: s.platforms.length
    delegate: Item {
        required property int index
        property var entry: s.platforms[index]
        x: entry.x-s.camera; y: entry.y; width:165; height:Math.max(72,500-entry.y)
        visible: x+width>0 && x<1000
        Image { x: 12; y: 10; width: 141; height: Math.max(1,parent.height-10); source: base+"architecture/"+s.background+"_support.png"; fillMode:Image.TileVertically; smooth:false; opacity:0.74 }
    }
 }
 Repeater {
    model: s.platforms.length
    delegate: Image {
        required property int index
        property var entry: s.platforms[index]
        x:entry.x-s.camera; y:entry.y; width:165; height:72
        visible:x+width>0 && x<1000
        source:base+"terrain/"+s.background+"_platform.png"
        fillMode:Image.Stretch; smooth:false
    }
 }
 Repeater {model: (s.objects).length;delegate:Item {required property int index; property var entry: (s.objects)[index];x:entry.x-s.camera-27;visible:x+width>0 && x<1000 && (!entry.secret || (Math.abs(entry.x-s.px)<220 && Math.abs(entry.feet-s.feet)<150));y:(entry.feet || 500)-70;width:54;height:70;Image {anchors.bottom:parent.bottom;width:54;height:54;source:entry.sprite?base+"ui/"+entry.sprite+".png":"";fillMode:Image.PreserveAspectFit;smooth:false} Text {anchors.horizontalCenter:parent.horizontalCenter;text:entry.hint;color:"wheat";visible:Math.abs(entry.x-s.px)<85 && Math.abs((entry.feet || 500)-s.feet)<65;font.pixelSize:13}}}
 Repeater {model: (s.enemies).length;delegate:Item {id: enemyVisual; required property int index; property var entry: (s.enemies)[index]; property real impactStart: -10; property bool hitNow: !!entry.hit; onHitNowChanged: { if (hitNow) impactStart = win.animTime }
    visible:x+width> -80 && x<1080 && y+height+verticalWorld.y > -90 && y+verticalWorld.y < 690; width:entry.boss?250:90;height:entry.boss?250:90;x:entry.x-s.camera-width/2;y:500-height-(entry.lift||0);
    Image {
        visible: win.combatFx && entry.hp > 0
        anchors.horizontalCenter: parent.horizontalCenter
        y: parent.height-8; width: parent.width*0.85; height: 16
        source: win.fxBase+"shadow.png"; opacity: 0.7
    }
    Image {
        visible: win.combatFx && entry.windup && entry.hp>0
        anchors.horizontalCenter: parent.horizontalCenter
        y: parent.height-48; width: parent.width*1.5; height: 65
        source: win.fxBase+(entry.boss ? "crimson" : "amber")+".png"
        opacity: 0.35+0.2*Math.sin(win.animTime*12)
    }
    Rectangle {
        visible: entry.boss && entry.hp > 0 && s.effects && s.bossPhase === 2
        anchors.horizontalCenter: parent.horizontalCenter; anchors.bottom: parent.bottom
        width: 200; height: 28; radius: 14; color: "#40d72c40"; border.color: "#a0ed4558"
        opacity: 0.65 + 0.25*Math.sin(win.animTime*7)
    }
    Image {
    property string pose: entry.hp <= 0 ? "death" : entry.hit ? "hurt" : entry.strike ? "attack" : entry.windup ? "windup" : entry.moving ? "walk" : "idle"
    property int frame: !enemyVisual.visible ? 0 : pose === "death" ? Math.max(0,Math.min(7,Math.floor((1-(entry.death||0)/0.65)*8))) : Math.floor(win.animTime*(pose === "idle" ? 5 : 12))%8
    width: parent.height*192/108; height: width
    x: (parent.width-width)/2; y: parent.height-height*156/192
    property bool newArt: !entry.boss && ["wanderer", "soldier", "hound", "priest"].indexOf(entry.sprite) >= 0
    property string newPose: pose === "walk" ? (enemyVisual.visible && Math.floor(win.animTime*7)%2 ? "walk" : "idle") : pose === "hurt" || pose === "death" ? "idle" : pose
    source: newArt ? base+"enemy_new/"+entry.sprite+"/"+newPose+".png" : base+"enemy_frames/"+entry.sprite+"/"+pose+frame+".png"
    fillMode: Image.Stretch; smooth: false; cache: true
    mirror: entry.x>s.px
    opacity: entry.hp<=0 ? Math.min(1,(entry.death||0)*4) : newArt && entry.hit ? 0.65 : 1
    } 
    Image {
        visible: entry.boss && s.bossPhase === 2 && entry.hp > 0 && s.effects
        width: parent.height*192/108; height: width
        x: (parent.width-width)/2; y: parent.height-height*156/192
        source: base+"ui/boss_aura.png"
        opacity: 0.48 + 0.15*Math.sin(win.animTime*6)
        fillMode: Image.Stretch; smooth: true
 }
    Item {
        id: impactFx
        property real age: Math.max(0, win.animTime-enemyVisual.impactStart)
        property real progress: Math.min(1, age/0.30)
        visible: win.combatFx && enemyVisual.visible && age < 0.30
        anchors.horizontalCenter: parent.horizontalCenter; y: parent.height*0.46
        width: 1; height: 1
        Image { x:-35; y:-35; width:70; height:70; source:win.fxBase+"gold.png"; opacity:0.8*Math.pow(1-impactFx.progress,2) }
        Repeater {
            model: win.highEffects ? 12 : 6
            delegate: Rectangle {
                required property int index
                property real phase: impactFx.progress
                property real angle: index*2.399
                property bool ember: index%3===0
                x: Math.cos(angle)*phase*(22+index%4*9)
                y: Math.sin(angle)*phase*42 + 18*phase*phase
                width: ember?3:5; height: ember?3:2; radius: ember?1.5:0
                rotation: angle*180/Math.PI
                color: ember ? "#a93b43" : index%2 ? "#fff1b8" : "#f89c49"
                opacity: Math.pow(1-phase,1.4)
            }
        }
    }
 Rectangle {visible:entry.hp>0 && !entry.boss;anchors.horizontalCenter:parent.horizontalCenter;y:-6;width:55;height:5;color:"#2a1c20";Rectangle {width:parent.width*Math.max(0,entry.hp/entry.maxHp);height:parent.height;color:"#ae343b"}} Text {anchors.horizontalCenter:parent.horizontalCenter;y:-29;text:"!";color:"#ffd16b";font.pixelSize:22;visible:entry.windup} Text {anchors.horizontalCenter:parent.horizontalCenter;y:-42;text:entry.damage||"";color:"#ffe3a0";font.bold:true;font.pixelSize:19;visible:entry.hit&&entry.damage>0}}}
 Repeater {
    model: (s.effects ? s.objects : []).length
    delegate: Rectangle {
        required property int index; property var entry: (s.effects ? s.objects : [])[index]
        visible: x > -20 && x < 1020 && (entry.sprite === "checkpoint_active" || entry.sprite === "potion" || entry.sprite === "loot")
        x: entry.x - s.camera - 3; y: 465 + Math.sin(win.animTime * 3 + entry.x) * 8
        width: 6; height: 6; radius: 3; color: entry.sprite === "checkpoint_active" ? "#87d5ff" : "#ffd897"
        opacity: 0.55 + 0.35 * Math.sin(win.animTime * 4 + entry.x)
    }
 }
 Repeater {
    model: (s.level === 4 && s.effects ? s.enemies : []).length
    delegate: Item {
        required property int index; property var entry: (s.level === 4 && s.effects ? s.enemies : [])[index]
        visible: entry.boss && entry.hp > 0 && (entry.windup || (s.bossEffect || 0) > 0)
        x: entry.x - s.camera; y: 500
        property real radiusPx: s.bossRadius || 160
        property bool casting: entry.windup
        property real progress: casting ? 0 : Math.max(0,Math.min(1,1-(s.bossEffect||0)/0.3))
        // Wave: identical horizontal radius to Battle::GetBossRadius().
        Rectangle {
            visible: s.bossAttack === 2 && parent.casting
            x: -parent.radiusPx; y: -10; width: parent.radiusPx*2; height: 10
            color: "#50b92348"; border.color: "#e97692"; radius: 4
        }
        Image {
            visible: s.bossAttack === 2 && !parent.casting
            width: parent.radiusPx*2*Math.max(0.1,parent.progress); height: 90*Math.max(0.1,parent.progress)
            x: -width/2; y: -height/2-18; source: base+"ui/boss_wave.png"
            opacity: 1-parent.progress*0.8; smooth: true
        }
        Image {
            visible: s.bossAttack === 1 && !parent.casting
            x: s.bossPhase===2 ? -110 : -85; y: -150
            width: s.bossPhase===2 ? 220 : 170; height: 145
            source: base+"ui/boss_slash.png"; opacity: 1-parent.progress; mirror: entry.x>s.px
        }
        Repeater {
            model: s.bossAttack === 3 ? 2 : 0
            delegate: Image {
                required property int index
                x: (index===0?-130:130)-36-20; y: -65; width: 72; height: 65
                source: base+"ui/boss_portal.png"; opacity: 0.65+0.3*Math.sin(win.animTime*10)
            }
        }
        Text {
            visible: parent.casting; anchors.horizontalCenter: parent.horizontalCenter; y: -275
            text: s.bossAttack===1 ? "ROYAL CLEAVE" : s.bossAttack===2 ? "WAVE OF MADNESS" : "SUMMON SHADOWS"
            color: "#f4be96"; font.family: "Georgia"; font.pixelSize: 13; style: Text.Outline; styleColor: "#210b15"
        }
    }
 }
 Repeater {model: (s.shots).length;delegate:Item {required property int index; property var entry: (s.shots)[index];x:entry.x-s.camera-17;y:entry.y-17;width:34;height:34;Image {anchors.centerIn:parent;width:64;height:64;source:win.fxBase+"violet.png";visible:win.combatFx;opacity:0.75+0.2*Math.sin(win.animTime*14)} Rectangle {anchors.centerIn:parent;width:14;height:14;radius:7;color:"#e68aff";border.color:"#ffe6ff"}}}
 Repeater {
    model: s.airDash && win.combatFx ? (win.highEffects ? 4 : 2) : 0
    delegate: Image {
        required property int index
        x: hero.x - (s.right ? 1 : -1) * (index + 1) * 19
        y: hero.y; width: hero.width; height: hero.height
        source: hero.source; mirror: hero.mirror
        fillMode: Image.PreserveAspectFit; smooth: true
        opacity: (0.28 - index * 0.055) * (1 - 0.5 * s.airDashProgress)
    }
 }
 Image {
    visible: win.combatFx && s.session && s.alive && s.grounded
    x: s.px-s.camera-35; y: s.feet-7; width:70; height:15
    source: win.fxBase+"shadow.png"; opacity:0.8
 }
 Image {
    visible: opacity>0.005 && win.combatFx && s.alive
    x: s.px-s.camera-86; y: s.feet-103; width:172; height:132
    source: win.fxBase+win.chargeLight+".png"
    opacity: win.combatFx && (s.exceed||0)>0 ? 0.28+(s.exceed||0)*0.13 : 0
    Behavior on opacity { NumberAnimation { duration:220 } }
 }
 Image {
    id: hero
    visible: s.session
    x: s.px-s.camera-width/2; y: s.feet-height; width:142; height:108
    property string pose: !s.alive ? "down" : (s.dodging || s.airDash) ? "roll" : s.attacking ? (s.spin ? "spin" : (s.skill===1 || s.skill===3) ? "slash3" : (s.skill===2 || s.skill===4) ? "slash2" : !s.grounded ? "slash2" : s.combo===2 ? "slash2" : s.combo===3 ? "slash3" : "attack") : !s.grounded ? "jump" : s.moving ? "run" : "idle"
    property int frame: s.attacking ? Math.max(0,Math.min(3,Math.floor((s.attackProgress||0)*4))) : pose === "roll" ? Math.min(3,Math.floor(Math.max(0,(s.airDash ? s.airDashProgress : s.dodgeProgress)||0)*4)) : pose === "idle" ? 0 : pose === "run" ? Math.floor(win.animTime*14)%8 : Math.max(0,Math.min(3,Math.floor((win.animTime-poseStart)*6)))
    property real poseStart: 0
    property bool newMovement: pose === "idle" || pose === "run" || pose === "jump"
    property string frameName: pose === "down" ? "death"+Math.max(0,Math.min(3,Math.floor((win.animTime-deathStart)*5))) : pose+frame
    property int charge: Math.max(0,Math.min(3,s.exceed||0))
    property real deathStart: -1
    onPoseChanged: {
        poseStart = win.animTime
        if (pose === "down") deathStart = win.animTime
        else deathStart = -1
    }
    source: base + "assassin111/" + frameName + (newMovement && charge>0 ? "_"+charge : "") + ".png"
    opacity: 1
    // Bottom-anchored breathing: no sprite swaps and no displacement of the feet.
    transform: Scale {
        origin.x: hero.width / 2
        origin.y: hero.height * 0.89
        xScale: hero.pose === "idle" ? 1 + 0.004 * Math.sin(win.animTime * 2.4) : 1
        yScale: hero.pose === "idle" ? 1 + 0.012 * Math.sin(win.animTime * 2.4) : 1
        Behavior on xScale { NumberAnimation { duration: 45 } }
        Behavior on yScale { NumberAnimation { duration: 45 } }
    }
    fillMode: Image.PreserveAspectFit; smooth:true; cache:true
    mirror: !(s.dodging?s.dodgeRight:s.attacking?s.attackRight:s.right)
    layer.enabled: win.highEffects && win.combatFx && charge > 0 && s.alive
    layer.textureSize: Qt.size(284,216)
    layer.effect: MultiEffect {
        shadowEnabled: true
        shadowColor: win.chargeTint
        shadowBlur: 0.55
        shadowOpacity: 0.65
        shadowHorizontalOffset: 0
        shadowVerticalOffset: 0
        blurMax: 12
        autoPaddingEnabled: true
    }
 }
 Text { visible:win.gameplayActive && (s.parrying || s.counterReady); x:s.px-s.camera-75; y:s.feet-133; width:150; horizontalAlignment:Text.AlignHCenter; color:s.counterReady?"#f9d67d":"#b9e9ff"; font.pixelSize:14; text:s.counterReady?"COUNTER READY — J":"PARRY" }
 Image { visible:win.combatFx && s.parrying; x:s.px-s.camera-55; y:s.feet-108; width:110; height:108; source:win.fxBase+"ice.png"; opacity:0.7 }
 // Blade trail follows the real combat progress and facing.
 Item {
    visible: win.combatFx && s.alive && s.attacking && !s.spin
    property real p: Math.max(0,Math.min(1,s.attackProgress||0))
    property bool faceRight: s.attackRight
    width: s.skill===2 ? 194 : s.skill===1 ? 144 : 134; height: s.skill===2 ? 65 : 110
    x: s.px-s.camera+(faceRight ? -12 : 12-width); y: s.feet-(s.skill===2 ? 85 : 112)
    opacity: Math.max(0,Math.sin(Math.PI*Math.max(0,Math.min(1,(p-0.22)/0.78))))
    Image { anchors.fill:parent; visible: win.highEffects; source:win.fxBase+"slash_halo.png"; mirror:!parent.faceRight; rotation:s.skill===2 ? 0 : s.combo===3?(parent.faceRight?65:-65):0 }
    Image { anchors.fill:parent; source:win.fxBase+"slash.png"; mirror:!parent.faceRight; rotation:s.skill===2 ? 0 : s.combo===3?(parent.faceRight?65:-65):0 }
    Rectangle {
        visible: s.skill===2
        anchors.verticalCenter: parent.verticalCenter
        width: (parent.width-24)*Math.min(1,parent.p*2); height: 3; radius: 2
        color: "#e9dcff"; opacity: 0.85; anchors.horizontalCenter: parent.horizontalCenter
    }
 }
 Image {
    visible: win.combatFx && s.spin && s.attacking && s.alive
    x:s.px-s.camera-110; y:s.feet-100; width:220; height:110
    source:win.fxBase+"amber.png"
    opacity:0.58*Math.sin(Math.PI*Math.max(0,Math.min(1,s.attackProgress||0)))
 }

 Image {
    visible: s.session && s.alive && s.spin && s.attacking
    x: s.px-s.camera-110; y: s.feet-92
    width: 220; height: 90
    source: base+"combat/spin"+Math.max(0,Math.min(7,Math.floor((s.attackProgress||0)*8)))+".png"
    smooth: true; cache: true
 }
 Item {
    x: 0; y: 540; width: 1000; height: 60; clip: true
    Repeater {
        model: 2
        delegate: Image {
            required property int index
            x: index * 1000 - ((s.camera * 1.25) % 1000); y: 0; width: 1000; height: 60
            source: base + "atmosphere/" + s.background + "_foreground.png"; smooth: false
        }
    }
 }
 }
 Image {
    anchors.fill:parent; source:win.fxBase+"vignette.png"
    visible:win.combatFx; opacity:0.48; smooth:true
 }
 MouseArea {anchors.fill:parent;enabled:s.page<0&&!s.scene&&!s.inventory&&!s.traveling;onClicked: { keys.forceActiveFocus(); game.Attack() }}
 Item {
    visible: s.session && s.page < 0 && !s.scene && !s.inventory
    x: 18; y: 15; width: 350; height: 105
    Image { anchors.fill: parent; source: base+"ui/hud_frame756.png"; smooth: true }
    Image { x: 14; y: 17; width: 62; height: 62; source: base+"ui/assassin_portrait.png"; fillMode: Image.PreserveAspectFit }
    Text { x: 91; y: 87; visible: (s.secretsTotal || 0)>0; text: "SECRETS " + (s.secretsFound || 0) + " / " + s.secretsTotal; color: "#e3c99a"; font.pixelSize: 10 }
    Text { x: 91; y: 6; text: s.background.toUpperCase(); color: "#e1c69a"; font.family: "Georgia"; font.pixelSize: 13 }
    Rectangle {
        x: 91; y: 27; width: 242; height: 17; color: "#26151c"; clip: true
        Rectangle { height: parent.height; width: parent.width*Math.max(0,Math.min(1,(s.hp||0)/(s.maxHp||1))); color: "#69343a"; Behavior on width { NumberAnimation { duration: 450 } } }
        Rectangle { height: parent.height; width: parent.width*Math.max(0,Math.min(1,(s.hp||0)/(s.maxHp||1))); gradient: Gradient { GradientStop {position:0;color:"#e65550"} GradientStop {position:0.45;color:"#a82230"} GradientStop {position:1;color:"#641323"} } Behavior on width { NumberAnimation { duration: 95 } } }
        Text { anchors.centerIn: parent; text: s.hp+" / "+s.maxHp; color: "#fff1dd"; font.pixelSize: 11; style: Text.Outline; styleColor: "#4e1720" }
    }
    Rectangle { x: 91; y: 51; width: 193; height: 9; color: "#19261d"; Rectangle { height: parent.height; width: parent.width*Math.max(0,Math.min(1,(s.stamina||0)/(s.maxStamina||1))); gradient: Gradient {GradientStop {position:0;color:"#9dc674"} GradientStop {position:1;color:"#3d6e45"}} } }
    Row { x: 94; y: 70; spacing: 10; Repeater {model:3; delegate: Rectangle {required property int index; width: 12; height: 12; rotation:45; color: index<(s.exceed||0)?["#ffe3a0","#ff9d46","#ef5363"][index]:"#352930"; border.color:"#c7a36c"; border.width: 2 } } }
    Text {x: 157; y: 69; text: "FOES "+(s.remaining||0)+(s.poison?"  ·  POISONED":""); color: s.poison?"#bce28b":"#d6bb91"; font.pixelSize:12}
 }
 Item {visible:s.session&&s.page<0&&!s.scene&&!s.inventory;x:750;y:52;width:224;height:42
 Rectangle {anchors.fill:parent;color:"#a9141118";radius:3;border.color:"#816445"}
 Text {x:10;y:5;text:s.level===4?"DEFEAT THE FALLEN KING":s.remaining>0?"CLEAR THE AREA":"REACH THE RIGHT EDGE";color:"#ead3aa";font.family:"Georgia";font.pixelSize:12}
 Rectangle {x:10;y:26;width:204;height:5;color:"#39303a";Rectangle {width:6;height:9;y:-2;x:198*Math.max(0,Math.min(1,(s.px||0)/Math.max(1,s.worldWidth||1)));color:"#e5bd70";radius:2}}
 }
 Text { x:750; y:105; visible:win.gameplayActive && s.level<4; text:"STAGE " + s.level + " / 4"; color:"#dec59b"; font.pixelSize:14 }
 Text { x:750; y:126; visible:win.gameplayActive && s.skill>0; text:s.skill===1?"CRESCENT SLASH":s.skill===2?"PHANTOM PIERCE":s.skill===3?"LAUNCHER":"COUNTER"; color:"#f6c779"; font.pixelSize:14 }
 Text { x:750; y:148; visible:win.gameplayActive; text:"T  30 ST   ·   Y  40 ST"; color: (s.stamina||0)<30 ? "#b47979" : "#d0b58e"; font.pixelSize:11 }
 Text {anchors.right:parent.right;anchors.top:parent.top;anchors.margins:20;color:"#a0e896";text:win.fps+" FPS";visible:s.fpsCounter && (win.gameplayActive || s.scene>0);font.pixelSize:18}
 Text { x: 20; y: 125; visible:s.session && s.page<0 && !s.scene && !s.inventory; text: "AIR JUMP " + (s.airJumpReady ? "◆" : "◇") + "    AIR DASH " + (s.airDashReady ? "◆" : "◇"); color:"#e0c89f"; font.pixelSize:12 }
 Text {anchors.bottom:parent.bottom;anchors.horizontalCenter:parent.horizontalCenter;anchors.bottomMargin:10;color:"wheat";text:"A/D Move · Space Jump x2 · J/Mouse Attack · Q Spin · U Launch · G Parry · T Crescent · Y Pierce · Shift Dodge / Air dash · E Exceed · F Interact · H Heal · I Inventory · Auto travel";font.pixelSize:12;visible:s.page<0&&!s.scene&&!s.inventory && s.level!==4}
 Item {
    id: bossHud
    property var king: { for(var i=0;i<(s.enemies||[]).length;++i) if(s.enemies[i].boss) return s.enemies[i]; return null }
    visible: s.level===4 && s.page<0 && !s.scene && !s.inventory && king!==null && king.hp>0
    anchors.horizontalCenter: parent.horizontalCenter; y: 522; width: 620; height: 54
    Image { anchors.fill: parent; source: base+"ui/boss_frame756.png" }
    Text { anchors.horizontalCenter:parent.horizontalCenter; y:0; text: "THE FALLEN KING  ·  PHASE "+s.bossPhase; color: s.bossPhase===2?"#ff9a9d":"#e8c99c"; font.family:"Georgia"; font.pixelSize:16; style:Text.Outline; styleColor:"#24151d" }
    Rectangle {
        x: 36; y: 27; width: 548; height: 13; color: "#2b161c"; clip:true
        property real ratio: bossHud.king ? Math.max(0,Math.min(1,bossHud.king.hp/Math.max(1,bossHud.king.maxHp))) : 0
        Rectangle {height:parent.height; width:parent.width*parent.ratio; color:"#774139"; Behavior on width {NumberAnimation {duration:450}}}
        Rectangle {height:parent.height; width:parent.width*parent.ratio; gradient:Gradient {GradientStop {position:0;color:s.bossPhase===2?"#ff657b":"#d75b49"} GradientStop {position:1;color:"#74172b"}} Behavior on width {NumberAnimation {duration:100}}}
        Rectangle {x: parent.width*0.4; width: 2; height:parent.height; color:"#e8c28a"}
    }
    Text {anchors.horizontalCenter:parent.horizontalCenter; y:26; text:bossHud.king?bossHud.king.hp+" / "+bossHud.king.maxHp:""; color:"#fff2db";font.pixelSize:11;style:Text.Outline;styleColor:"#471424"}
 }
 Text {anchors.centerIn:parent;color:"#dca2a2";font.pixelSize:32;text:"YOU DIED — R to respawn";visible:s.session&&!s.alive&&s.page<0&&!s.scene}
 Rectangle {visible:s.inventory;anchors.fill:parent;color:"#e9141118";MouseArea {anchors.fill:parent;onWheel:wheel=>{game.Scroll(wheel.angleDelta.y>0?-1:1);wheel.accepted=true}}Column {anchors.centerIn:parent;spacing:12;Text {text:"INVENTORY";color:"wheat";font.pixelSize:32}ListView {id:inv;width:620;height:360;clip:true;model: (s.items).length;currentIndex:s.selected;interactive:false;onCurrentIndexChanged:positionViewAtIndex(currentIndex,ListView.Contain);delegate:Rectangle {required property int index; property var entry: (s.items)[index];width:620;height:40;color:index===s.selected?"#6b543b":"#302831";Image {x:8;y:4;width:32;height:32;source:base+"ui/"+(/elixir|potion/i.test(entry)?"potion":/armor|armour/i.test(entry)?"armor":/amulet|heart/i.test(entry)?"amulet":"sword")+".png";fillMode:Image.PreserveAspectFit} Text {anchors.fill:parent;anchors.leftMargin:49;anchors.rightMargin:8;verticalAlignment:Text.AlignVCenter;color:"wheat";text:entry;elide:Text.ElideRight}}}Text {text:"Wheel / arrows · Enter use · I close";color:"wheat"}}}
 Rectangle {anchors.fill:parent;visible:s.page>=0;color:"#d9110e15";Image {anchors.fill:parent;source:base+"ui/menu.png";opacity:0.65;fillMode:Image.PreserveAspectCrop}Column {anchors.centerIn:parent;spacing:10;visible:s.page===0||s.page===2;Text {anchors.horizontalCenter:parent.horizontalCenter;text:s.page===0?"MYSTHEAVEN":"PAUSED";font.pixelSize:54;font.family:"Georgia";color:"#e5cba2"}GoldButton {text:s.page===0?"New game":"Resume";onClicked:{if(s.page===0){if(s.session)confirm.open();else game.NewGame()}else game.Continue();keys.forceActiveFocus()}}GoldButton {visible:s.page===0;text:"Continue";enabled:s.session;onClicked:{game.Continue();keys.forceActiveFocus()}}GoldButton {text:"Settings";onClicked:{win.backPage=s.page;game.Menu(1)}}GoldButton {text:"Controls";onClicked:{win.backPage=s.page;game.Menu(3)}}GoldButton {visible:s.page===2;text:"Save progress";onClicked:game.Save()}GoldButton {visible:s.page===2;text:"Main menu";onClicked:game.Menu(0)}GoldButton {text:"Exit";onClicked:Qt.quit()}Text {text:s.notice;color:"wheat"}}
 Column {
    anchors.centerIn: parent; spacing: 4; visible: s.page === 1
    Text { text: "SETTINGS"; font.family: "Georgia"; font.pixelSize: 36; color: "wheat" }
    GoldButton { text: "New game: " + ["Easy", "Normal", "Hard"][s.difficulty]; onClicked: game.Cycle(0,1) }
    GoldButton { text: "Window: " + s.width + " × " + s.height; onClicked: game.Cycle(1,1) }
    GoldButton { text: s.mode ? "Fullscreen" : "Windowed"; onClicked: game.Cycle(2,1) }
    GoldButton { text: "Visual effects: " + (s.effects ? "On" : "Off"); onClicked: game.Cycle(5,1) }
    GoldButton { text: "Effects quality: " + (win.highEffects ? "High" : "Balanced"); enabled: s.effects; onClicked: win.highEffects = !win.highEffects }
    GoldButton { text: "FPS counter: " + (s.fpsCounter ? "On" : "Off"); onClicked: game.Cycle(4,1) }
    Text { text: "Music: " + s.music + "%"; color: "wheat"; font.pixelSize: 17 }
    Slider { width: 300; height: 28; from: 0; to: 100; stepSize: 5; snapMode: Slider.SnapAlways; value: s.music; focusPolicy: Qt.NoFocus; onMoved: win.choose(7,Math.round(s.music/5),Math.round(value/5)) }
    Text { text: "Effects volume: " + s.effectsVolume + "%"; color: "wheat"; font.pixelSize: 17 }
    Slider { width: 300; height: 28; from: 0; to: 100; stepSize: 5; snapMode: Slider.SnapAlways; value: s.effectsVolume; focusPolicy: Qt.NoFocus; onMoved: win.choose(8,Math.round(s.effectsVolume/5),Math.round(value/5)) }
    GoldButton { text: "Apply and back"; onClicked: {win.applyScreen();game.Menu(win.backPage);keys.forceActiveFocus()} }
 }

 Column {anchors.centerIn:parent;spacing:20;visible:s.page===3;Text {text:"A/D — Move\nSpace — Jump / press again in air\nJ / left mouse — Attack\nT — Crescent / Y — Pierce\nU — Launcher / G — Parry / J — Counter\nQ — Spin    Shift — Dodge / air dash\nE — Exceed    H — Heal\nF — Interact    I — Inventory\nClear area and reach right edge    R — Respawn\nEsc — Pause    F11 — Fullscreen";color:"wheat";font.pixelSize:23}GoldButton{text:"Back";onClicked:{game.Menu(win.backPage);keys.forceActiveFocus()}}}}
 // Separate cinematic stage. No simulation steps are performed while s.scene is set.
 Item {
    id: cinematic
    anchors.fill: parent
    z: 1000
    clip: true
    property int sceneId: s.scene || 0
    property real time: 0
    property real duration: sceneId === 5 ? 40 : sceneId === 1 ? 18 : sceneId >= 6 ? 10 : 15
    property real progress: Math.min(1, time / duration)
    property int beat: Math.min(2, Math.floor(progress*3))
    property bool ritual: sceneId === 1 && time < 12
    property bool endingScene: sceneId === 5
    property int endingBeat: Math.min(4, Math.floor(time / 8))
    property real endingPhase: Math.max(0, Math.min(1, (time-endingBeat*8)/8))
    property var endingTitles: ["I — THE FALLEN KING", "II — THE LAST TRUTH", "III — THE PRICE", "IV — THE NEW KING", "V — EPILOGUE"]
    property var endingLines: [
        "The king falls. Beneath the throne, the prison of the Abyss begins to break.",
        "The Heart of Heaven was never a gift. The broken seal returned you to life.",
        "ASSASSIN: If the seal demands a keeper, let it be me.",
        "The seven lights return. A new king binds the darkness to himself.",
        "The kingdom is saved. The king is not."
    ]
    property bool flashback: sceneId === 3 && beat === 1
    property string locationArt: ritual || flashback || endingScene || sceneId === 4 || sceneId === 9 ? "citadel" : sceneId === 1 || sceneId === 6 ? "outskirts" : sceneId === 2 || sceneId === 7 ? "cathedral" : "forest"
    property var captions: [[],
        ["Seven gods sealed the Abyss.", "The king broke the seal.", "Among the ashes, you awaken."],
        ["The cathedral remembers.", "The Heart was a prison, not a gift.", "Find the truth beneath the ruins."],
        ["The forest remembers your death.", "You fell beside the royal altar.", "The broken seal brought you back."],
        ["The Fallen King awaits.", "KING: I tried to save them all.", "ASSASSIN: Then I will end this."],
        ["The king falls. The seal begins to fail.", "You choose to bear the darkness.", "MystHeaven lives. Its new king will never be free."],
        ["The royal orders.", "The ritual must not be disturbed.", "The Heart will save us all."],
        ["A monk's last prayer.", "Seven gods forged a prison.", "Forgive us for our silence."],
        ["A torn journal.", "You fell beside the altar.", "The darkness refused to let you die."],
        ["The king's confession.", "I feared death.", "Now the throne demands a keeper."]]
    visible: sceneId > 0
    onSceneIdChanged: time = 0
    FrameAnimation {
        running: cinematic.visible && win.active && !s.traveling
        onTriggered: {
            cinematic.time += Math.min(0.10, Math.max(0,frameTime))
            if (cinematic.time >= cinematic.duration && cinematic.sceneId > 0) {
                game.Dismiss()
                Qt.callLater(function() { keys.forceActiveFocus() })
            }
        }
    }
    Rectangle { anchors.fill: parent; color: "#09070d" }
    Image {
        anchors.centerIn: parent
        width: parent.width * (1.07 + cinematic.progress*0.14)
        height: parent.height * (1.07 + cinematic.progress*0.14)
        source: base + cinematic.locationArt + "_background_pan.png"
        fillMode: Image.PreserveAspectCrop
        smooth: true
        opacity: cinematic.ritual && cinematic.beat === 1 ? 0.63 : 0.92
    }
    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0; color: "#a508060e" }
            GradientStop { position: 0.55; color: "#1809070e" }
            GradientStop { position: 1; color: "#df08060b" }
        }
    }
    Repeater {
        model: s.effects ? 18 : 0
        delegate: Rectangle {
            required property int index
            x: (index * 137 + cinematic.time * (6 + index % 5)) % 1000
            y: 505 - ((index * 83 + cinematic.time * (10 + index % 4)) % 450)
            width: 2 + index % 2; height: width; radius: width / 2
            color: cinematic.ritual ? "#df705e" : "#dfc39a"
            opacity: 0.18 + 0.25 * Math.pow(Math.sin(cinematic.time + index), 2)
        }
    }
    // The king is an independent actor, not the real combat entity.
    Image {
        visible: cinematic.ritual || cinematic.endingScene || cinematic.sceneId === 4 || cinematic.flashback || cinematic.sceneId === 9
        x: cinematic.endingScene ? 540 : 555
        y: 230; width: 245; height: 245
        source: base + "enemy_frames/fallen_king/" + (cinematic.endingScene ? "death"+Math.min(7,Math.floor(cinematic.time*2)) : "idle"+(Math.floor(cinematic.time*5)%8)) + ".png"
        opacity: cinematic.endingScene ? Math.max(0,1-cinematic.time/8) : 1
        fillMode: Image.PreserveAspectFit
        mirror: false; smooth: true
    }
    // The Heart of Heaven: seven seal lights, a glowing core and expanding rings.
    Item {
        id: seal
        x: 500-110 + (cinematic.endingScene ? bind*22 : 0); y: 220-110 + (cinematic.endingScene ? bind*115 : 0); width:220; height:220
        visible: cinematic.ritual || cinematic.flashback || cinematic.endingScene || cinematic.sceneId === 7 || cinematic.sceneId === 8
        property bool broken: cinematic.ritual && cinematic.time >= 6 || cinematic.flashback
        property real bind: cinematic.endingScene ? Math.max(0,Math.min(1,(cinematic.time-16)/13)) : 0
        property color energy: broken || (cinematic.endingScene && bind < 0.7) ? "#e64258" : "#e6c58b"
        Repeater {
            model: 3
            delegate: Rectangle {
                required property int index
                property real phase: (cinematic.time*0.55+index/3)%1
                anchors.centerIn: parent
                width: (42+phase*150)*(1-seal.bind*0.45); height: width; radius: width/2
                color: "transparent"; border.width: 2; border.color: seal.energy
                opacity: (1-phase)*0.6
            }
        }
        Rectangle {
            anchors.centerIn: parent; width: 40*(1-seal.bind*0.65); height: width; rotation: 45
            color: seal.energy; border.color: "#fff0d0"; border.width: 2
            opacity: 0.72+0.23*Math.sin(cinematic.time*6)
        }
        Repeater {
            model: 7
            delegate: Rectangle {
                required property int index
                property real angle: index*2*Math.PI/7+cinematic.time*(seal.broken ? 0.85 : 0.16)
                property real orbit: (seal.broken ? 65+20*Math.sin(cinematic.time*3+index) : 65)*(1-seal.bind*0.65)
                x: 104+Math.cos(angle)*orbit; y: 104+Math.sin(angle)*orbit
                width: 12; height: 12; rotation: 45
                color: seal.energy; border.color: "#fff0cb"; opacity: seal.broken ? 0.35+0.3*Math.sin(cinematic.time*5+index) : 0.9
            }
        }
    }
    Image {
        visible: cinematic.sceneId === 2 || cinematic.sceneId === 7
        x: 620; y: 300; width: 150; height: 165
        source: base+"enemy_frames/faceless_monk/idle"+(Math.floor(cinematic.time*4)%8)+".png"
        opacity: cinematic.sceneId === 2 ? Math.max(0.2,0.9-cinematic.progress*0.65) : 0.72
        fillMode: Image.PreserveAspectFit; smooth: true
    }
    Image {
        visible: cinematic.sceneId >= 6 && cinematic.sceneId <= 9
        x: 450; y: 300; width: 100; height: 100
        source: base+"ui/note.png"; fillMode: Image.PreserveAspectFit; smooth: false
        opacity: 0.65+0.25*Math.sin(cinematic.time*2)
    }
    // Staged hero movement uses the existing assassin frames.
    Image {
        id: sceneHero
        visible: !cinematic.ritual && cinematic.sceneId <= 5
        property bool walking: cinematic.endingScene ? cinematic.time >= 10 && cinematic.time < 18 : cinematic.sceneId === 4 ? cinematic.time < 6 : cinematic.time > 1 && cinematic.time < 5 && cinematic.sceneId !== 1
        property real travel: cinematic.endingScene ? Math.max(0,Math.min(1,(cinematic.time-10)/8)) : Math.max(0,Math.min(1,(cinematic.time-1)/5))
        property bool kneeling: (cinematic.endingScene && cinematic.time >= 18 && cinematic.time < 24) || cinematic.sceneId === 1 && cinematic.time < 15 || cinematic.flashback
        x: cinematic.endingScene ? 175+travel*245 : 200+travel*115
        y: cinematic.endingScene ? 322-travel*30 : 322
        width: 205; height: 155
        source: base+"assassin111/"+(kneeling ? "death2" : walking ? "run"+(Math.floor(cinematic.time*8)%8) : "idle0")+".png"
        fillMode: Image.PreserveAspectFit; smooth: true
    }
    // Bound energy rises around the new ruler; the final crown is a symbolic seal.
    Item {
        visible: cinematic.endingScene && cinematic.time >= 20
        x: sceneHero.x+sceneHero.width/2-75; y: sceneHero.y-15; width:150; height:170
        opacity: Math.max(0,Math.min(1,(cinematic.time-20)/4))
        Repeater {
            model: 12
            delegate: Rectangle {
                required property int index
                property real phase: (cinematic.time*0.45+index/12)%1
                x: 75+Math.sin(index*2.4+cinematic.time*2)*(35+phase*35)
                y: 150-phase*155; width: 3; height: 12; radius: 2
                color: "#e85270"; opacity: 1-phase
            }
        }
        Text { anchors.horizontalCenter: parent.horizontalCenter; y: -12; text: "♛"; font.pixelSize: 38; color: "#e4c58b"; opacity: Math.max(0,Math.min(1,(cinematic.time-26)/3)) }
    }
    Rectangle {
        anchors.fill: parent; color: "#e94959"
        opacity: cinematic.ritual ? Math.max(0,1-Math.abs(cinematic.time-6.0)*2)*0.72 : 0
    }
    // A controlled red-to-gold pulse marks the restoration of the seal.
    Rectangle {
        anchors.fill: parent; color: cinematic.time < 24 ? "#8e102e" : "#e6c58b"
        visible: cinematic.endingScene
        opacity: 0.25 * Math.max(0, 1-Math.abs(cinematic.time-24)/1.5)
    }
    Rectangle {
        anchors.fill: parent; color: "#09070c"
        visible: cinematic.endingScene && cinematic.endingBeat === 4
        opacity: Math.min(0.92, cinematic.endingPhase*2)
    }
    Rectangle { x:0; y:0; width:parent.width; height:58; color:"#09070c" }
    Rectangle { x:0; y:parent.height-92; width:parent.width; height:92; color:"#09070c" }
    Text {
        anchors.horizontalCenter: parent.horizontalCenter; y: 18
        text: cinematic.endingScene ? cinematic.endingTitles[cinematic.endingBeat] : (s.title || "MYSTHEAVEN"); color:"#e6c79c"; font.family:"Georgia"; font.pixelSize:23
    }
    Text {
        anchors.horizontalCenter: parent.horizontalCenter; y: 520; width: 900
        text: cinematic.endingScene ? cinematic.endingLines[cinematic.endingBeat] : cinematic.sceneId > 0 && cinematic.sceneId < cinematic.captions.length ? cinematic.captions[cinematic.sceneId][cinematic.beat] : ""
        opacity: cinematic.endingScene ? Math.min(1, cinematic.endingPhase*8, (1-cinematic.endingPhase)*8) : Math.min(1, (cinematic.progress * 3 % 1) * 8, (1 - cinematic.progress * 3 % 1) * 8)
        color: "#f0dfc6"; font.pixelSize: 17; horizontalAlignment: Text.AlignHCenter; wrapMode: Text.WordWrap
    }
    Text {
        anchors.horizontalCenter: parent.horizontalCenter; y: 472
        visible: cinematic.endingScene && cinematic.time >= 32
        text: "MYSTHEAVEN — NEW KING"; font.family:"Georgia"; font.pixelSize: 34; color:"#e9cb91"
        opacity: Math.min(1,Math.max(0,(cinematic.time-32)/2))
    }
    Rectangle {
        x: 250; y: 584; width:500; height:2; color:"#362b32"
        Rectangle { width: parent.width*cinematic.progress; height:2; color:"#ad9167" }
    }
    Rectangle {
        anchors.fill: parent; color: "#09070c"
        opacity: Math.max(0,1-cinematic.time/1.1,1-(cinematic.duration-cinematic.time)/1.2)
    }
    MouseArea { anchors.fill: parent; acceptedButtons: Qt.AllButtons; onWheel: function(wheel) { wheel.accepted = true } }
    GoldButton {
        anchors.right: parent.right; anchors.top: parent.top; anchors.margins: 12
        implicitWidth: 145; implicitHeight: 35; font.pixelSize: 14
        text: "Skip scene"
        onClicked: { if (cinematic.sceneId > 0 && !s.traveling) game.Dismiss(); Qt.callLater(function(){ keys.forceActiveFocus() }) }
    }
 }
 }
 }
 Item {
    id: journey
    anchors.fill: parent; z: 10000
    visible: s.traveling === true
    property real t: s.travelTime || 0
    property real progress: Math.max(0, Math.min(1, (t - 0.4) / 2.25))
    property int destination: s.travelDestination || 1
    property var names: ["", "ASHEN OUTSKIRTS", "SUNKEN CATHEDRAL", "BLOODTHORN FOREST", "CITADEL OF THE FALLEN"]
    property var arts: ["", "outskirts", "cathedral", "forest", "citadel"]
    Rectangle { anchors.fill: parent; color: "black"; opacity: Math.max(0, Math.min(1, s.travelFade || 0)) }
    Item {
        width: 1000; height: 600; anchors.centerIn: parent
        scale: Math.min(journey.width / width, journey.height / height)
        clip: true
        opacity: Math.max(0, Math.min(1, (journey.t - 0.4) / 0.35, (3.0 - journey.t) / 0.35))
        visible: opacity > 0
        Image {
            width: 1500; height: 600
            x: -journey.progress * 350
            source: base + "atmosphere/" + journey.arts[journey.destination] + "_sky.png"
            fillMode: Image.PreserveAspectCrop; smooth: true
        }
        Rectangle { anchors.fill: parent; color: "#45090811" }
        Image {
            x: -journey.progress * 300; y: 445; width: 1536; height: 155
            source: base + "terrain/" + journey.arts[journey.destination] + "_floor.png"
            fillMode: Image.Tile; smooth: false
        }
        Image {
            x: 155 + journey.progress * 510; y: 445 - height; width: 190; height: 144
            source: base + "assassin111/run" + Math.floor(journey.t * 12) % 8 + ".png"
            fillMode: Image.PreserveAspectFit; smooth: true; cache: true
        }
        Rectangle { anchors.top: parent.top; width: parent.width; height: 58; color: "#09070c" }
        Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 85; color: "#09070c" }
        Text { anchors.horizontalCenter: parent.horizontalCenter; y: 19; text: "THE JOURNEY CONTINUES"; color: "#d9bc90"; font.family: "Georgia"; font.pixelSize: 20 }
        Text { anchors.horizontalCenter: parent.horizontalCenter; y: 534; text: journey.names[journey.destination] || ""; color: "#ead6b4"; font.family: "Georgia"; font.pixelSize: 26 }
        Rectangle { x: 320; y: 584; width: 360; height: 2; color: "#443842"
            Rectangle { width: parent.width * journey.progress; height: 2; color: "#c9a56b" }
        }
    }
    MouseArea { anchors.fill: parent; acceptedButtons: Qt.AllButtons; onWheel: function(wheel) { wheel.accepted = true } }
    GoldButton {
        anchors.top: parent.top; anchors.right: parent.right; anchors.margins: 20
        implicitWidth: 150; implicitHeight: 38; font.pixelSize: 15
        text: "Skip journey"
        visible: journey.t < 3.0
        onClicked: game.Dismiss()
    }
 }
 Dialog {id:confirm;title:"Start a new game?";standardButtons:Dialog.Yes|Dialog.No;modal:true;anchors.centerIn:parent;onAccepted:{game.NewGame();Qt.callLater(function(){keys.forceActiveFocus()})}onRejected:Qt.callLater(function(){keys.forceActiveFocus()})}
}

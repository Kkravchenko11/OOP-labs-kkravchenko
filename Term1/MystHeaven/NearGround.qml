pragma ComponentBehavior: Bound
import QtQuick

Item {
    id: near
    required property real camera
    required property int level
    // Near lip of the walkway. Cache a few hand-sized groups at double
    // resolution and move them as one layer, slightly faster than the floor.
    readonly property real offset: camera*1.08
    Repeater {
        model: 5
        delegate: Canvas {
            id: strip
            required property int index
            readonly property int tile: index+5*Math.ceil((near.offset/360-index-1)/5)
            width: 720; height: 304
            scale: 0.5
            transformOrigin: Item.TopLeft
            x: tile*360-near.offset; y: 448
            onTileChanged: requestPaint()
            Connections {
                target: near
                function onLevelChanged() { strip.requestPaint() }
            }
            onPaint: {
                const c=getContext("2d")
                c.reset(); c.clearRect(0,0,720,304); c.scale(2,2)
                let seed=933+tile*177+near.level*383
                function rand() { seed=(seed*16807)%2147483647; return seed/2147483647 }
                const edge=["#ad6344","#478799","#b83736","#945146"][near.level-1]
                const mid=["#522d2c","#214353","#5a1827","#452636"][near.level-1]
                const dark="#130e1b"
                function stroke(x,y,u,v,col,w) {
                    c.strokeStyle=col; c.lineWidth=w
                    c.beginPath(); c.moveTo(x,y); c.lineTo(u,v); c.stroke()
                }
                // Continuous shadow along the near edge, with identical
                // endpoints so neighbouring strips meet without a seam.
                c.fillStyle=dark
                c.beginPath(); c.moveTo(0,152); c.lineTo(0,108)
                for(let k=1;k<36;++k)
                    c.lineTo(k*10,97+rand()*11)
                c.lineTo(360,108); c.lineTo(360,152); c.fill()
                if(tile%3===1) {
                    for(let i=0;i<2;++i){
                        const px=38+i*239
                        stroke(px,47,px,135,dark,13);stroke(px-4,47,px-4,135,mid,2)
                        stroke(px-9,49,px+9,49,dark,5);stroke(px-8,47,px+8,47,edge,1)
                        stroke(px-8,62,px+8,62,mid,4)
                    }
                    for(let i=0;i<=30;++i){
                        const u=i/30
                        c.save();c.translate(38+239*u,55+142*u*(1-u))
                        c.rotate(Math.atan(142*(1-2*u)/239))
                        c.lineWidth=2.5;c.strokeStyle=dark
                        c.beginPath();c.ellipse(-6,-3,12,6);c.stroke()
                        stroke(-4,-3,3,-3,i%2 ? mid : edge,1)
                        c.restore()
                    }
                }
                for(let j=0;j<3;++j){
                    const cx=48+j*121+rand()*20
                    const floor=91+rand()*14
                    c.fillStyle=dark
                    c.beginPath(); c.moveTo(cx-55,115); c.lineTo(cx-38,floor)
                    c.lineTo(cx+30,floor-2); c.lineTo(cx+54,115); c.fill()
                    for(let k=0;k<6;++k){
                        const x=cx+rand()*80-40, y=floor+rand()*15
                        const w=6+rand()*14
                        c.fillStyle=dark;c.beginPath();c.moveTo(x-w,y+7);c.lineTo(x-w*0.4,y-3)
                        c.lineTo(x+w*0.46,y-5);c.lineTo(x+w,y+6);c.fill()
                        stroke(x-w*0.4,y-3,x+w*0.46,y-5,mid,2)
                    }
                    const bush=j===(tile*7+Math.floor(tile/3))%3
                    for(let k=0;k<(bush?34:18);++k){
                        const dx=(rand()-0.5)*64
                        const x=cx+dx, y=floor+rand()*10
                        const top=y-(bush?72:47)*(1-Math.abs(dx)/54)*(0.44+rand()*0.56)
                        const lean=dx*0.55+rand()*10-3
                        c.fillStyle=k%4 ? dark : mid
                        c.beginPath();c.moveTo(x-3,y);c.quadraticCurveTo(x-2,top+8,x+lean,top)
                        c.quadraticCurveTo(x+3,top+9,x+3,y);c.fill()
                        if(bush)for(let n=0;n<5;++n){
                            c.save();c.translate(x+lean*(1-n/6),top+5*n)
                            c.rotate((n%2?1:-1)*(0.5+rand()))
                            c.fillStyle=rand()<0.25 ? mid : dark
                            c.beginPath();c.moveTo(0,2);c.quadraticCurveTo(-7,-4,0,-13)
                            c.quadraticCurveTo(6,-5,0,2);c.fill()
                            if(rand()<0.3)stroke(0,-12,2,-8,edge,1)
                            c.restore()
                        }
                    }
                }
            }
        }
    }
}

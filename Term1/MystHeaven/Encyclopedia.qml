import QtQuick
import QtQuick.Controls.Basic

Rectangle {
    id: book
    objectName: "encyclopedia"
    required property bool uk
    required property var store
    signal closed()
    width: 928; height: 548; radius: 6
    color: "#f517141d"; border.color: "#ba9260"
    property int category: 0
    property int difficulty: 0
    property var rows: []
    property int selected: 0
    readonly property var current: rows[selected] || null
    property bool editing: false
    property int editIndex: -1
    property var draft: []
    property string message: ""
    property string confirmAction: ""
    property bool loaded: false
    function trText(a,b) { return uk ? a : b }
    readonly property var tabs: uk ? ["Усі","Персонажі","Вороги","Локації"] : ["All","Characters","Enemies","Locations"]
    readonly property var labels: {
        const common = uk ? ["Тип","Гра","Розробник","Рік"] : ["Type","Title","Developer","Year"]
        if (draft[0] === "Level") return common.concat(uk ?
            ["Номер","Назва","Складність (1–5)","Ліміт часу, с"] : ["Number","Name","Difficulty (1–5)","Time limit, s"])
        if (draft[0] === "Enemy") return common.concat(uk ?
            ["Ім’я","Тип ворога (0–3)","Інтелект (0–2)","Тип шкоди (0–3)","Здоров’я","Шкода","Репліка","Номер рівня"] :
            ["Name","Type (0–3)","Intelligence (0–2)","Damage type (0–3)","Health","Damage","Dialogue","Level"])
        return common.concat(uk ?
            ["Ім’я","Макс. здоров’я","Макс. витривалість","Безумство (0–100)","Exceed (0–3)","Спорядження","Здоров’я","Витривалість"] :
            ["Name","Max health","Max stamina","Madness (0–100)","Exceed (0–3)","Equipment","Health","Stamina"])
    }
    function refresh(record) {
        rows = store.Query(category,difficulty,search.text)
        selected = 0
        for (let i=0; i<rows.length; ++i)
            if (rows[i].record === record) selected = i
        list.positionViewAtIndex(selected,ListView.Contain)
    }
    function loadFile() {
        if (!store.Load()) {
            message = trText("Не вдалося прочитати каталог. Перевірте формат даних.","Cannot load catalog. Check file format.")
            return
        }
        loaded = true
        refresh(-1)
        message = trText("Каталог завантажено","Catalog loaded")
    }
    onVisibleChanged: if (visible && store && !loaded) loadFile()
    function choose(kind, rating) {
        category = kind
        difficulty = rating
        search.clear()
        message = ""
        refresh(-1)
    }
    function editRow(add) {
        editIndex = add ? -1 : current.record
        const base = ["MystHeaven","Кравченко Кіріл","2026"]
        if (!add) draft = current.fields.slice()
        else if (category === 3) draft = ["Level"].concat(base,["","",String(difficulty || 1),"0"])
        else if (category === 2) draft = ["Enemy"].concat(base,["","0","0","0","40","8","","1"])
        else draft = ["Warrior"].concat(base,["","100","100","0","0","","100","100"])
        message = ""
        editing = true
    }
    function fieldAt(i) { return inputs.itemAt(i) }
    function applyDraft() {
        const values = [draft[0]]
        for (let i=0; i<inputs.count; ++i) values.push(fieldAt(i).value.trim())
        const error = store.Apply(editIndex,values)
        if (error.length) {
            message = error==="duplicate" ? trText("Номер рівня вже зайнятий","Level number already exists")
                    : trText("Перевірте назви, діапазони чисел і формат полів.","Check names, numeric ranges and field formats.")
            return
        }
        editing = false
        choose(category,0)
        refresh(editIndex < 0 && rows.length ? rows[rows.length-1].record : editIndex)
        message = trText("Зміни застосовано. Збережіть файл.","Changes applied. Save the file.")
    }
    function saveFile() {
        const saved = store.Save()
        message = saved ? trText("Файл збережено","File saved") : trText("Помилка запису","Save failed")
        return saved
    }
    function back() {
        if (confirmAction) confirmAction = ""
        else if (editing) { editing = false; message = "" }
        else if (store.dirty) confirmAction = "exit"
        else closed()
    }
    Shortcut { sequence: "Escape"; enabled: book.visible; onActivated: book.back() }
    component LabelText: Text { color: "#ecd7b4"; font.pixelSize: 15; verticalAlignment: Text.AlignVCenter }
    component Action: Button {
        id: btn
        implicitHeight: 34; implicitWidth: 120; hoverEnabled: true
        property bool chosen: false
        background: Rectangle {
            radius: 3; color: btn.chosen || btn.down ? "#594031" : btn.hovered ? "#40303a" : "#261f29"
            border.color: btn.chosen || btn.hovered ? "#edbe77" : "#755747"
        }
        contentItem: LabelText {
            font.pixelSize: 14; text: btn.text; horizontalAlignment: Text.AlignHCenter
            color: btn.enabled ? "#ffe2b2" : "#847572"
        }
    }
    component Field: TextField {
        id: entry
        color: "#f4e5cb"; placeholderTextColor: "#998c92"; font.pixelSize: 14
        selectByMouse: true; leftPadding: 9
        background: Rectangle { radius: 3; color: "#100f16"; border.color: entry.activeFocus ? "#e8b96d" : "#57434a" }
    }
    Rectangle { anchors.fill: parent; anchors.margins: 6; color:"transparent"; border.color:"#4a393f" }
    LabelText { x:26; y:19; font.family:"Georgia"; font.pixelSize:29; text:book.trText("ЕНЦИКЛОПЕДІЯ","ENCYCLOPEDIA") }
    LabelText { x:365; y:25; font.pixelSize:13; color:"#bdaba0"; text:book.trText("Окремий каталог   /   Не змінює проходження","Separate catalog   /   Does not affect progress") }
    Action { x:778; y:18; text:book.trText("Назад  [Esc]","Back  [Esc]"); onClicked:book.back() }
    Item {
        visible: !book.editing; enabled: !book.confirmAction
        x:26; y:69; width:876; height:397
        Row {
            spacing:6
            Repeater {
                model:book.tabs
                Action { required property int index; required property string modelData
                    text:modelData; chosen:book.category===index; onClicked:book.choose(index,0) }
            }
        }
        Field { id: search; x:516; width:360; height:34; placeholderText:book.trText("Пошук за назвою або ім’ям","Search by name"); onTextEdited:book.refresh(-1) }
        LabelText { y:41; height:30; text:book.trText("Знайдено  ","Matches  ")+book.rows.length; color:"#c6a375" }
        Row {
            x:335; y:40; spacing:5; visible:book.category===3
            LabelText { width:178; height:30; horizontalAlignment:Text.AlignRight; text:book.trText("Складність рівня   ","Level difficulty   ") }
            Repeater {
                model:6
                Action { required property int index; width:56; height:30; text:index===0 ? book.tabs[0] : String(index)
                    chosen:book.difficulty===index; onClicked:{ book.difficulty=index;book.refresh(-1) } }
            }
        }
        Rectangle { y:79; width:371; height:316; color:"#100f16"; border.color:"#49383b" }
        ListView {
            id:list; y:82; x:3; width:365; height:310; clip:true; model:book.rows
            ScrollBar.vertical: ScrollBar {}
            delegate:Rectangle {
                required property int index
                required property var modelData
                width:list.width-10; height:38
                color:book.selected===index ? "#503640" : mouse.containsMouse ? "#34282f" : index%2 ? "#1f1b24" : "#18151d"
                LabelText { x:11; height:38; width:223; textFormat:Text.PlainText; text:modelData.name; elide:Text.ElideRight }
                LabelText { x:237; width:107; height:38; font.pixelSize:12; horizontalAlignment:Text.AlignRight; color:"#c3a27d"; text:book.tabs[modelData.kind] }
                MouseArea { id:mouse; anchors.fill:parent; hoverEnabled:true; onClicked: book.selected=index }
            }
        }
        Rectangle {
            x:385; y:79; width:491; height:316
            color:"#211b24"; border.color:"#695047"; radius:3
            LabelText { x:22; y:20; width:440; font.family:"Georgia"; font.pixelSize:23; elide:Text.ElideRight
                textFormat:Text.PlainText; text:book.current ? book.current.name : book.trText("Збігів немає","No matches") }
            Rectangle { x:22;y:62;width:447;height:1;color:"#674b43" }
            Flickable { id: descriptionArea; x:22; y:78; width:445; height:224; clip:true; contentHeight:details.height
                ScrollBar.vertical:ScrollBar {}
                LabelText { id:details; width:430; textFormat:Text.PlainText; wrapMode:Text.Wrap; lineHeight:1.35
                    text:book.current ? book.current.details : book.trText("Змініть умови пошуку або додайте запис.","Change the filters or add a record.")
                    onTextChanged:descriptionArea.contentY=0 }
            }
        }
    }
    Item {
        x:26;y:69;visible:book.editing
        LabelText { text:(book.editIndex<0 ? book.trText("Новий запис","New record") : book.trText("Редагування","Edit record"))+"   /   "+(book.draft[0]||"");font.pixelSize:19 }
        Grid {
            y:32; columns:2; columnSpacing:20; rowSpacing:4
            Repeater {
                id:inputs;model:book.editing ? book.draft.slice(1) : []
                Item {
                    required property string modelData
                    required property int index
                    property alias value: input.text
                    width:428;height:51
                    LabelText { text:book.labels[index+1];font.pixelSize:13;color:"#cca873" }
                    Field { id:input; y:18;width:426;height:32;text:modelData;maximumLength:768 }
                }
            }
        }
        LabelText { y:367;font.pixelSize:13; color:"#cdbcb1";text:book.draft[0]==="Warrior" ?
            book.trText("Спорядження   ·   тип:назва:сила   /   0:Старий меч:17;3:Еліксир:35","Gear   ·   type:name:power   /   0:Sword:17;3:Elixir:35") :
            book.trText("Назви обов’язкові. Вводьте цілі числа. Символ | зарезервовано.","Names are required. Use integers. The | character is reserved.") }
    }
    LabelText { x:26;y:469;font.pixelSize:13;color:"#dfb984"; text:book.message }
    LabelText { x:595;y:469;width:305; horizontalAlignment:Text.AlignRight;font.pixelSize:13; text:(book.store.dirty?"●  ":"")+"data/encyclopedia.txt" }
    Row {
        visible:!book.editing; enabled:!book.confirmAction; x:26;y:493;spacing:10
        Action { text:book.trText("Додати","Add");enabled:book.loaded;onClicked:book.editRow(true) }
        Action { text:book.trText("Змінити","Edit");enabled:!!book.current;onClicked:book.editRow(false) }
        Action { text:book.trText("Видалити","Delete");enabled:!!book.current;onClicked:book.confirmAction="remove" }
        Item { width:225;height:1 }
        Action { text:book.trText("Завантажити","Load");onClicked:book.store.dirty ? book.confirmAction="load" : book.loadFile() }
        Action { text:book.trText("Зберегти","Save");chosen:book.store.dirty;enabled:book.loaded;onClicked:book.saveFile() }
    }
    Row { visible:book.editing;x:650;y:493;spacing:8
        Action { text:book.trText("Скасувати","Cancel");onClicked:book.back() }
        Action { chosen:true;text:book.trText("Застосувати","Apply");onClicked:book.applyDraft() }
    }
    Rectangle {
        anchors.fill:parent;visible:!!book.confirmAction;color:"#cb100e16"
        MouseArea {anchors.fill:parent}
        Rectangle {
            anchors.centerIn:parent;width:500;height:150;color:"#211b24";border.color:"#b89466"
            LabelText { y:22;width:500;horizontalAlignment:Text.AlignHCenter
                text:book.confirmAction==="remove" ? book.trText("Видалити вибраний запис?","Delete this record?") :
                     book.confirmAction==="load" ? book.trText("Замінити незбережені зміни даними з файлу?","Replace unsaved changes with file contents?") :
                     book.trText("Зберегти зміни перед виходом?","Save before leaving?") }
            Row { anchors.horizontalCenter:parent.horizontalCenter;y:82;spacing:12
                Action { text:book.trText("Скасувати","Cancel");onClicked:book.confirmAction="" }
                Action { text:book.trText("Підтвердити","Confirm");chosen:true;onClicked:{
                    const action=book.confirmAction; book.confirmAction=""
                    if(action==="remove"){ book.store.Remove(book.current.record);book.refresh(-1);book.message=book.trText("Запис видалено. Збережіть файл.","Record removed. Save the file.") }
                    else if(action==="load")book.loadFile()
                    else if(book.saveFile())book.closed()
                } }
            }
        }
    }
}

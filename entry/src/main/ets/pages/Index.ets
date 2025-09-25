import hilog from '@ohos.hilog';
import { lang, taskpool } from '@kit.ArkTS';
import { emitter } from '@kit.BasicServicesKit';
import { Call } from './Task';
// import { DrawPageTask } from './TestTask';
import { MainPage, Native } from 'lib';

interface CustomObject {
  a: number;
  b: number;
}
interface CustomLib {
  // 定义的仓颉互操作函数，名称与仓颉侧注册名称一致
  addByObject(args: CustomObject): number;
}

declare class ArkTools { static forceFullGC(): void; static hintGC(): void; }
@Entry
@Component
struct Index {
  private call = new Call();
  private c: Native.CircleC = new Native.CircleC(this.call);
  @State message: string = 'Hello World';
  // private b: B = new B();
  // private a: A | null = null;
  // private cd: ex.CircleDemanding | null = null;
  // private ch: ex.CircleHttp | null = null;
  // private wait: boolean = true;

  aboutToAppear(): void {
    // this.a = new A(10, this.b.waiter);
  }

  async asyncHttp(){
    // let ret = await this.ch!.areaAsync();
    // console.log(`${ret}`)
  }

  async asyncTask(){
    // let  index = 0;
    // while (this.wait){
    //   index++
    //   console.log(`Async Task in progress`)
    //   if (index == 60000) {
    //     throw new Error('Async Task error');
    //   }
    // }
    // console.log(`Async Task done`)
  }

  async await1(){
    for (let i = 0; i < 10; i++) {
      await this.await2();
    }
  }

  async await2(){
    await this.asyncCalc();
  }

  async asyncCalc(){
    // let ret = await this.cd!.areaAsync();
    // console.log(`${ret}`)
  }

  async asyncClick(){
    // try {
    //   this.wait = true;
    //   let cd =  new ex.CircleDemanding(2);
    //   await cd.areaAsync();
    //   return;
    // } catch (e) {
    //   console.log(e);
    // }
  }
  build() {
    Row() {
      Column() {
        Text(this.message)
          .fontSize(50)
          .fontWeight(FontWeight.Bold)
          .onTouch(()=>{
            // const cjLib = requireCJLib("libohos_app_cangjie_entry.so") as CustomLib;
            // // 调用仓颉接口
            // let result = cjLib.addByObject({a: 1, b: 2});
            // console.log(`1 + 2 = ${result}`);
            // let sh: ex.Shape = new ex.Shape();
            // console.log("Creating some objects:");
            // let c: ex.Circle = new ex.Circle(10);
            // let nas: number = ex.Shape.nshapes;
            // const c = new ex.Circle(1);
            // const n = c.GetPointerAsNumber();
            // const b = new ex.Circle(
            //   { ptr: n }
            // );
            // console.log(`>>>${b.radius}`)
            // taskpool.execute(test, n);
            // ArkTools.forceFullGC();
            // let call = new Call();
            // let c: ex.CircleC = new ex.CircleC(this.call);

          })
          .onClick(() => {
            try{
              const e = new Native.CircleError(-1);
              e.Delete();
            }catch (e) {
              console.log(e);
            }


            const n = this.c.GetPointerAsNumber();
            this.c.area();
            //
            // // console.log(`>>>${b.radius}`)
            // // const cn = call.GetPointerAsNumber();
            taskpool.execute(test, n);
            // {
            //   // this.asyncClick();
            //   // this.asyncTask();
            // }

            // {
            //   this.wait = true;
            //   this.cd =  new ex.CircleDemanding(2);
            //   setTimeout(()=>{
            //     this.wait = false;
            //   }, 8000)
            //   this.asyncTask();
            // }

            // let sh: ex.Shape = new ex.Shape();
            // console.log("Creating some objects:");
            // let c: ex.Circle = new ex.Circle(10);
            // let nas: number = ex.Shape.nshapes;
            // let d: number = ex.Shape.Create();
            // let a: A = new A(10);
            // console.log("Created circle " + c.area());
            // histogramStatistic(c);
            // let s: ex.Square = new ex.Square(10);
            // console.log("Created square " + s.area());
            // histogramStatistic(this.a!);
            //
            // // ----- Access a static member -----
            // console.log("\nA total of " + ex.Shape.nshapes + " shapes were created"); // access static member as properties of the class object

            // hilog.info(0x0000, 'testTag', 'Test NAPI 2 + 3 = %{public}d', testNapi.add(2, 3));

            // let task: DrawPageTask = new DrawPageTask();
            // let _task: taskpool.Task = new taskpool.Task(taskExecute, task);
            // taskpool.execute(_task, taskpool.Priority.HIGH).then((result: Object) => {
            //   console.log("");
            // })
          })
      }
      .width('100%')
      MainPage().onClick(() => {
        // const n = this.c.GetPointerAsNumber();
        // this.c.area();

        // console.log(`>>>${b.radius}`)
        // const cn = call.GetPointerAsNumber();
        // taskpool.execute(test, n);
      })
    }
    .height('100%')
  }
}


@Concurrent
function test(n: number){
  // const call = new Call();
  // const b: Native.ex.CircleC = new Native.ex.CircleC(call);
  console.log(`Native.ex${Native.CircleC}`)
  const b = new Native.CircleC(
    { ptr: n }
  );
  console.log(`>>>${b.area()}`)
}
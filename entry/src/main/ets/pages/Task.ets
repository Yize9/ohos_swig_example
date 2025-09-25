// import { IUniqueSendable } from './IUniqueSendable';

// @Concurrent
// export function taskExecute(task: Task): /*Promise<*/boolean | void | null/*>*/ {
//   return task.execute();
// }
//
//
// @Sendable
// export class Task implements IUniqueSendable{
//   ptrId?: string
//   public execute(): /*Promise<*//*TaskResultModel | */boolean | null|void/*>*/{
// }
// }

@Sendable
export class Call{
  toTs(): number {
    console.log(`>>>>>>> call toTs`);
    return 1;
  }
}

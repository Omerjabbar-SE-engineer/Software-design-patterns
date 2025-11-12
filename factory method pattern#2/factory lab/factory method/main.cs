using System;
using System.Collections.Generic;

namespace VehicleFactory
{

    abstract class Feature
    {
        public abstract string GetFeatureDetails();
    }

      class ABSFeature : Feature
    {
        public override string GetFeatureDetails() => "ABS";
    }

    class CruiseControlFeature : Feature
    {
        public override string GetFeatureDetails() => "Cruise Control";
    }

    class EngineCapacityFeature : Feature
    {
        private string capacity;
        public EngineCapacityFeature(string capacity)
        {
            this.capacity = capacity;
        }
        public override string GetFeatureDetails() => $"Engine Capacity: {capacity}";
    }

    class HybridEngineFeature : Feature
    {
        public override string GetFeatureDetails() => "Hybrid Engine";
    }

    class EcoModeFeature : Feature
    {
        public override string GetFeatureDetails() => "Eco Mode";
    }

    class PushStartFeature : Feature
    {
        public override string GetFeatureDetails() => "Push Start";
    }

  
    abstract class Vehicle
    {
        protected List<Feature> Features = new List<Feature>();

        public void AddFeature(Feature feature)
        {
            Features.Add(feature);
        }

        public List<Feature> GetFeatures()
        {
            return Features;
        }
    }

   
    class SUV : Vehicle { }
    class Sedan : Vehicle { }
    class Hatchback : Vehicle { }


    abstract class VehicleCreator
    {
        private Vehicle currentVehicle;

        public Vehicle CurrentVehicle
        {
            get { return currentVehicle; }
            set { currentVehicle = value; }
        }

        public abstract void CreateVehicle(string engineCapacity, bool isHybrid);
    }

    class SUVCreator : VehicleCreator
    {
        public SUVCreator(string engineCapacity, bool isHybrid)
        {
            this.CurrentVehicle = new SUV();
            CreateVehicle(engineCapacity, isHybrid);
        }

        public override void CreateVehicle(string engineCapacity, bool isHybrid)
        {
            CurrentVehicle.AddFeature(new ABSFeature());
            CurrentVehicle.AddFeature(new CruiseControlFeature());
            CurrentVehicle.AddFeature(new EngineCapacityFeature(engineCapacity));
            if (isHybrid)
                CurrentVehicle.AddFeature(new HybridEngineFeature());
        }
    }

    class SedanCreator : VehicleCreator
    {
        public SedanCreator(string engineCapacity, bool isHybrid)
        {
            this.CurrentVehicle = new Sedan();
            CreateVehicle(engineCapacity, isHybrid);
        }

        public override void CreateVehicle(string engineCapacity, bool isHybrid)
        {
            CurrentVehicle.AddFeature(new ABSFeature());
            CurrentVehicle.AddFeature(new CruiseControlFeature());
            CurrentVehicle.AddFeature(new EngineCapacityFeature(engineCapacity));
            if (isHybrid)
                CurrentVehicle.AddFeature(new HybridEngineFeature());
            CurrentVehicle.AddFeature(new EcoModeFeature());
        }
    }

    class HatchbackCreator : VehicleCreator
    {
        public HatchbackCreator(string engineCapacity, bool isHybrid)
        {
            this.CurrentVehicle = new Hatchback();
            CreateVehicle(engineCapacity, isHybrid);
        }

        public override void CreateVehicle(string engineCapacity, bool isHybrid)
        {
            CurrentVehicle.AddFeature(new ABSFeature());
            CurrentVehicle.AddFeature(new EngineCapacityFeature(engineCapacity));
            if (isHybrid)
                CurrentVehicle.AddFeature(new HybridEngineFeature());
            CurrentVehicle.AddFeature(new PushStartFeature());
        }
    }


    class MainApp
    {
        static void Main()
        {
            Console.WriteLine("Enter engine capacity (e.g., 3.5L, 2.0L):");
            string engineCapacity = Console.ReadLine();

            Console.WriteLine("Is the vehicle hybrid? (yes/no):");
            bool isHybrid = Console.ReadLine().ToLower() == "yes";

            VehicleCreator[] creators = new VehicleCreator[3];
            creators[0] = new SUVCreator(engineCapacity, isHybrid);
            creators[1] = new SedanCreator(engineCapacity, isHybrid);
            creators[2] = new HatchbackCreator(engineCapacity, isHybrid);

            foreach (var creator in creators)
            {
                Console.WriteLine("\n" + creator.GetType().Name + " -->");
                foreach (Feature feature in creator.CurrentVehicle.GetFeatures())
                {
                    Console.WriteLine("  " + feature.GetFeatureDetails());
                }
            }

            Console.ReadKey();
        }
    }
}
